#include "comm/icommunicationchannel.h"

QString commTypeToString(CommType t) {
  switch (t) {
  case CommType::Serial:
    return "Serial";
  case CommType::Tcp:
    return "TCP";
  case CommType::Can:
    return "CAN";
  }
  return "Unknown";
}

CommType commTypeFromIndex(int idx) {
  switch (idx) {
  case 0:
    return CommType::Serial;
  case 1:
    return CommType::Tcp;
  case 2:
    return CommType::Can;
  default:
    return CommType::Serial;
  }
}