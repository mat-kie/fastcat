// Include related header (for cc files)
#include "fastcat/jsd/el1259.h"

// Include c then c++ libraries
#include <string.h>

#include <cmath>
#include <iostream>

// Include external then project includes
#include "fastcat/yaml_parser.h"

fastcat::El1259::El1259()
{
  MSG_DEBUG("Constructed El1259");

  state_       = std::make_shared<DeviceState>();
  state_->type = EL1259_STATE;
}

bool fastcat::El1259::ConfigFromYaml(const YAML::Node& node)
{
  bool retval = ConfigFromYamlCommon(node);
  jsd_set_slave_config((jsd_t*)context_, slave_id_, jsd_slave_config_);
  return retval;
}

bool fastcat::El1259::ConfigFromYamlCommon(const YAML::Node& node)
{
  if (!ParseVal(node, "name", name_)) {
    return false;
  }
  state_->name = name_;

  jsd_slave_config_.configuration_active = true;
  jsd_slave_config_.driver_type          = JSD_DRIVER_TYPE_EL1259;
  snprintf(jsd_slave_config_.name, JSD_NAME_LEN, "%s", name_.c_str());

  // The EL1259 declares only a DC-Synchron OpMode in its ESI, so SYNC0 must be
  // active for the PreOp->SafeOp transition. loop_period_ (seconds) is set by
  // Manager::SetLoopPeriod() before ConfigFromYaml() runs, so it is valid here.
  jsd_slave_config_.dc_sync0_enable   = true;
  jsd_slave_config_.dc_sync0_cycle_ns =
      (loop_period_ > 0.0) ? (uint32_t)(1.0e9 * loop_period_) : 1000000;
  jsd_slave_config_.dc_sync0_shift_ns = 0;

  return true;
}

bool fastcat::El1259::Read()
{
  jsd_el1259_read((jsd_t*)context_, slave_id_);

  const jsd_el1259_state_t* jsd_state =
      jsd_el1259_get_state((jsd_t*)context_, slave_id_);

  state_->el1259_state.input_ch1 = jsd_state->input[0];
  state_->el1259_state.input_ch2 = jsd_state->input[1];
  state_->el1259_state.input_ch3 = jsd_state->input[2];
  state_->el1259_state.input_ch4 = jsd_state->input[3];
  state_->el1259_state.input_ch5 = jsd_state->input[4];
  state_->el1259_state.input_ch6 = jsd_state->input[5];
  state_->el1259_state.input_ch7 = jsd_state->input[6];
  state_->el1259_state.input_ch8 = jsd_state->input[7];

  state_->el1259_state.output_ch1 = jsd_state->output[0];
  state_->el1259_state.output_ch2 = jsd_state->output[1];
  state_->el1259_state.output_ch3 = jsd_state->output[2];
  state_->el1259_state.output_ch4 = jsd_state->output[3];
  state_->el1259_state.output_ch5 = jsd_state->output[4];
  state_->el1259_state.output_ch6 = jsd_state->output[5];
  state_->el1259_state.output_ch7 = jsd_state->output[6];
  state_->el1259_state.output_ch8 = jsd_state->output[7];

  return true;
}

fastcat::FaultType fastcat::El1259::Process()
{
  jsd_el1259_process((jsd_t*)context_, slave_id_);
  return NO_FAULT;
}

bool fastcat::El1259::Write(DeviceCmd& cmd)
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

    jsd_el1259_write_single_channel((jsd_t*)context_, slave_id_, ch - 1,
                                    cmd.el1259_write_channel_cmd.level);

  } else if (cmd.type == EL1259_WRITE_ALL_CHANNELS_CMD) {
    uint8_t output_array[JSD_EL1259_NUM_DO_CHANNELS] = {
        cmd.el1259_write_all_channels_cmd.channel_ch1,
        cmd.el1259_write_all_channels_cmd.channel_ch2,
        cmd.el1259_write_all_channels_cmd.channel_ch3,
        cmd.el1259_write_all_channels_cmd.channel_ch4,
        cmd.el1259_write_all_channels_cmd.channel_ch5,
        cmd.el1259_write_all_channels_cmd.channel_ch6,
        cmd.el1259_write_all_channels_cmd.channel_ch7,
        cmd.el1259_write_all_channels_cmd.channel_ch8};

    jsd_el1259_write_all_channels((jsd_t*)context_, slave_id_, output_array);

  } else {
    ERROR("Bad EL1259 Command");
    return false;
  }
  return true;
}
