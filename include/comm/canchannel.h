#pragma once
#include "comm/icommunicationchannel.h"
#include <QCanBus>
#include <QCanBusDevice>

class CanChannel : public ICommunicationChannel {
  Q_OBJECT
public:
  explicit CanChannel(QObject *parent = nullptr);
  bool open(const QString &spec) override; // interface name e.g. can0
  void close() override;
  bool send(const QByteArray &data) override;
  QString name() const override { return "CAN"; }
private slots:
  void onFramesReceived();

private:
  QCanBusDevice *m_dev{nullptr};
};