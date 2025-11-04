#include "comm/communicationfactory.h"
#include "comm/canchannel.h"
#include "comm/serialchannel.h"
#include "comm/tcpchannel.h"

ICommunicationChannel *CommunicationFactory::create(CommType type,
                                                    QObject *parent) {
  switch (type) {
  case CommType::Serial:
    return new SerialChannel(parent);
  case CommType::Tcp:
    return new TcpChannel(parent);
  case CommType::Can:
    return new CanChannel(parent);
  }
  return nullptr;
}
