#pragma once
#include "comm/icommunicationchannel.h"
#include <memory>

class CommunicationFactory {
public:
  static ICommunicationChannel *create(CommType type,
                                       QObject *parent = nullptr);
};