#include <gtest/gtest.h>

#include "PiSubmarine/Proximity/Telemetry/Api/IProviderMock.h"
#include "PiSubmarine/Proximity/Telemetry/Protobuf/Deserializer.h"
#include "PiSubmarine/Proximity/Telemetry/Protobuf/Serializer.h"
#include "PiSubmarine/Telemetry/Api/IRawSourceMock.h"

namespace PiSubmarine::Proximity::Telemetry::Protobuf
{
    TEST(SerializerTest, RoundTripsProximityState)
    {
        Api::IProviderMock providerMock;
        const Api::State expectedState{.Distance = 0.7_m};

        EXPECT_CALL(providerMock, GetState())
            .WillOnce(testing::Return(Error::Api::Result<Api::State>(expectedState)));

        Serializer serializer(providerMock);
        const auto rawResult = serializer.GetRaw();

        ASSERT_TRUE(rawResult.has_value());
        EXPECT_FALSE(rawResult->empty());

        ::PiSubmarine::Telemetry::Api::IRawSourceMock rawSourceMock;
        EXPECT_CALL(rawSourceMock, GetRaw())
            .WillOnce(testing::Return(Error::Api::Result<std::vector<std::byte>>(*rawResult)));

        Deserializer deserializer(rawSourceMock);
        const auto stateResult = deserializer.GetState();

        ASSERT_TRUE(stateResult.has_value());
        EXPECT_EQ(*stateResult, expectedState);
    }
}
