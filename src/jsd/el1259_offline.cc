// Include related header (for cc files)
#include "fastcat/jsd/el1259_offline.h"

// Include c then c++ libraries
#include <string.h>

#include <cmath>
#include <iostream>

// Include external then project includes
#include "fastcat/yaml_parser.h"

bool fastcat::El1259Offline::ConfigFromYaml(const YAML::Node& node)
{
  return ConfigFromYamlCommon(node);
}

bool fastcat::El1259Offline::Read() { return true; }

fastcat::FaultType fastcat::El1259Offline::Process()
{
  return DeviceBase::Process();
}

bool fastcat::El1259Offline::Write(DeviceCmd& cmd)
{
  // If device supports async SDO requests
  AsyncSdoRetVal sdoResult = WriteAsyncSdoRequest(cmd);
  if (sdoResult != SDO_RET_VAL_NOT_APPLICABLE) {
    return (sdoResult == SDO_RET_VAL_SUCCESS);
  }

  if (cmd.type == EL1259_WRITE_CHANNEL_CMD) {
    uint8_t ch = cmd.el1259_write_channel_cmd.channel;
    if (ch < 1 || ch > JSD_EL1259_NUM_DO_CHANNELS) {
      ERROR("Channel must be in range (1,%u)", JSD_EL1259_NUM_DO_CHANNELS);
      return false;
    }
    switch (ch) {
      case 1:
        state_->el1259_state.output_ch1 = cmd.el1259_write_channel_cmd.level;
        break;
      case 2:
        state_->el1259_state.output_ch2 = cmd.el1259_write_channel_cmd.level;
        break;
      case 3:
        state_->el1259_state.output_ch3 = cmd.el1259_write_channel_cmd.level;
        break;
      case 4:
        state_->el1259_state.output_ch4 = cmd.el1259_write_channel_cmd.level;
        break;
      case 5:
        state_->el1259_state.output_ch5 = cmd.el1259_write_channel_cmd.level;
        break;
      case 6:
        state_->el1259_state.output_ch6 = cmd.el1259_write_channel_cmd.level;
        break;
      case 7:
        state_->el1259_state.output_ch7 = cmd.el1259_write_channel_cmd.level;
        break;
      case 8:
        state_->el1259_state.output_ch8 = cmd.el1259_write_channel_cmd.level;
        break;
      default:
        ERROR("Bad Channel value");
        break;
    }
    return true;

  } else if (cmd.type == EL1259_WRITE_ALL_CHANNELS_CMD) {
    state_->el1259_state.output_ch1 =
        cmd.el1259_write_all_channels_cmd.channel_ch1;
    state_->el1259_state.output_ch2 =
        cmd.el1259_write_all_channels_cmd.channel_ch2;
    state_->el1259_state.output_ch3 =
        cmd.el1259_write_all_channels_cmd.channel_ch3;
    state_->el1259_state.output_ch4 =
        cmd.el1259_write_all_channels_cmd.channel_ch4;
    state_->el1259_state.output_ch5 =
        cmd.el1259_write_all_channels_cmd.channel_ch5;
    state_->el1259_state.output_ch6 =
        cmd.el1259_write_all_channels_cmd.channel_ch6;
    state_->el1259_state.output_ch7 =
        cmd.el1259_write_all_channels_cmd.channel_ch7;
    state_->el1259_state.output_ch8 =
        cmd.el1259_write_all_channels_cmd.channel_ch8;

  } else {
    ERROR("Bad EL1259 Command");
    return false;
  }
  return true;
}
