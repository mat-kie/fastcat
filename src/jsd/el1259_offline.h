#ifndef FASTCAT_EL1259_OFFLINE_H_
#define FASTCAT_EL1259_OFFLINE_H_

// Include related header (for cc files)

// Include c then c++ libraries

// Include external then project includes
#include "fastcat/jsd/el1259.h"

namespace fastcat
{
class El1259Offline : public El1259
{
 public:
  bool      ConfigFromYaml(const YAML::Node& node) override;
  bool      Read() override;
  FaultType Process() override;
  bool      Write(DeviceCmd& cmd) override;
};

}  // namespace fastcat

#endif
