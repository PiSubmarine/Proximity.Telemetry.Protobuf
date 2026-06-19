include("${_build_cmake_local}")

set(protobuf_MODULE_COMPATIBLE TRUE)
find_package(Protobuf CONFIG REQUIRED)

set(PROXIMITY_TELEMETRY_PROTO "${CMAKE_CURRENT_SOURCE_DIR}/PiSubmarine/Proximity/Telemetry/Protobuf/Proximity.proto")
protobuf_generate_cpp(PROXIMITY_TELEMETRY_PROTO_SRCS PROXIMITY_TELEMETRY_PROTO_HDRS "${PROXIMITY_TELEMETRY_PROTO}")

message("Adding library: ${PISUBMARINE_MODULE_NAME}")
add_library(${PISUBMARINE_MODULE_NAME}
        PiSubmarine/Proximity/Telemetry/Protobuf/Deserializer.cpp
        PiSubmarine/Proximity/Telemetry/Protobuf/ErrorCode.cpp
        PiSubmarine/Proximity/Telemetry/Protobuf/Serializer.cpp
        "../public/PiSubmarine/Proximity/Telemetry/Protobuf/Deserializer.h"
        "../public/PiSubmarine/Proximity/Telemetry/Protobuf/ErrorCode.h"
        "../public/PiSubmarine/Proximity/Telemetry/Protobuf/Serializer.h"
        ${PROXIMITY_TELEMETRY_PROTO_SRCS}
        ${PROXIMITY_TELEMETRY_PROTO_HDRS})
target_include_directories(${PISUBMARINE_MODULE_NAME} PUBLIC "../public" PRIVATE "${CMAKE_CURRENT_BINARY_DIR}")
PiSubmarineInitTarget(${PISUBMARINE_MODULE_NAME})

PiSubmarineAddDependency("https://github.com/PiSubmarine/Proximity.Telemetry.Api.git" "")
target_link_libraries(${PISUBMARINE_MODULE_NAME} PUBLIC PiSubmarine.Proximity.Telemetry.Api)

PiSubmarineAddDependency("https://github.com/PiSubmarine/Telemetry.Api.git" "")
target_link_libraries(${PISUBMARINE_MODULE_NAME} PUBLIC PiSubmarine.Telemetry.Api)

target_link_libraries(${PISUBMARINE_MODULE_NAME} PRIVATE protobuf::libprotobuf)
