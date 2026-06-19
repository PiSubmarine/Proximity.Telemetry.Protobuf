#include "PiSubmarine/Proximity/Telemetry/Protobuf/Serializer.h"

#include <string>

#include "PiSubmarine/Error/Api/MakeError.h"
#include "PiSubmarine/Proximity/Telemetry/Protobuf/ErrorCode.h"
#include "Proximity.pb.h"

namespace PiSubmarine::Proximity::Telemetry::Protobuf
{
    Serializer::Serializer(const Api::IProvider& provider)
        : m_Provider(provider)
    {
    }

    Error::Api::Result<std::vector<std::byte>> Serializer::GetRaw() const
    {
        const auto stateResult = m_Provider.GetState();
        if (!stateResult.has_value())
        {
            return std::unexpected(stateResult.error());
        }

        ::pisubmarine::proximity::telemetry::protobuf::State protoState;
        if (stateResult->Distance.has_value())
        {
            protoState.set_distance_meters(stateResult->Distance->Value);
        }

        std::string serialized;
        if (!protoState.SerializeToString(&serialized))
        {
            return std::unexpected(Error::Api::MakeError(
                Error::Api::ErrorCondition::DeviceError,
                make_error_code(ErrorCode::SerializationFailed)));
        }

        std::vector<std::byte> bytes;
        bytes.reserve(serialized.size());
        for (const char character : serialized)
        {
            bytes.push_back(static_cast<std::byte>(character));
        }

        return bytes;
    }
}
