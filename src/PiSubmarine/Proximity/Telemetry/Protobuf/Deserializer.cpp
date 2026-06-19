#include "PiSubmarine/Proximity/Telemetry/Protobuf/Deserializer.h"

#include "PiSubmarine/Error/Api/MakeError.h"
#include "PiSubmarine/Proximity/Telemetry/Protobuf/ErrorCode.h"
#include "Proximity.pb.h"

namespace PiSubmarine::Proximity::Telemetry::Protobuf
{
    namespace
    {
        [[nodiscard]] Error::Api::Error MakeProximityTelemetryError(
            const Error::Api::ErrorCondition condition,
            const ErrorCode code)
        {
            return Error::Api::MakeError(condition, make_error_code(code));
        }
    }

    Deserializer::Deserializer(const ::PiSubmarine::Telemetry::Api::IRawSource& rawSource)
        : m_RawSource(rawSource)
    {
    }

    Error::Api::Result<Api::State> Deserializer::GetState() const
    {
        const auto rawResult = m_RawSource.GetRaw();
        if (!rawResult.has_value())
        {
            return std::unexpected(rawResult.error());
        }

        ::pisubmarine::proximity::telemetry::protobuf::State protoState;
        if (!protoState.ParseFromArray(reinterpret_cast<const char*>(rawResult->data()), static_cast<int>(rawResult->size())))
        {
            return std::unexpected(MakeProximityTelemetryError(
                Error::Api::ErrorCondition::ContractError,
                ErrorCode::DeserializationFailed));
        }

        Api::State state{};
        if (protoState.has_distance_meters())
        {
            state.Distance = Meters{protoState.distance_meters()};
        }

        return state;
    }
}
