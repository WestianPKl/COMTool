#pragma once
#include "support.hpp"
#include <span>
#include <vector>
#include <cstdint>
#include "protocol/microdaq_types.hpp"

bool ping_response(const ResponseFrame& response);
ControllerInfo controller_info_response(const ResponseFrame& response);
CardsInfo cards_info_response(const ResponseFrame& response);
CardInfo power_card_info_response(const ResponseFrame& response);
CommunicationState communication_status_response(const ResponseFrame& response);
bool identify_card_response(const ResponseFrame& response);
GetOutputResponse get_output_response(const ResponseFrame& response);
SetOutputResponse set_output_response(const ResponseFrame& response);
GetPwmResponse get_pwm_response(const ResponseFrame& response);
SetPwmResponse set_pwm_response(const ResponseFrame& response);
ADCData adc_data_response(const ResponseFrame& response);
INAData ina_data_response(const ResponseFrame& response);
bool communication_config_response(const ResponseFrame& response);
CommunicationBytes communication_bytes_response(const ResponseFrame& response);
CommunicationBit communication_bit_response(const ResponseFrame& response);
CommunicationCAN communication_can_response(const ResponseFrame& response);
ResponseFrame parse_response(std::span<const uint8_t> buffer);