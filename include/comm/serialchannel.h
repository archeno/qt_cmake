#pragma once
#include "comm/icommunicationchannel.h"
#include <QSerialPort>

class SerialChannel : public ICommunicationChannel {
  Q_OBJECT
public:
  explicit SerialChannel(QObject *parent = nullptr);
  bool open(const QString &spec) override; // format: PORT,BAUD
  void close() override;
  bool send(const QByteArray &data) override;
  QString name() const override { return "Serial"; }
private slots:
  void onReadyRead();

private:
  QSerialPort *m_port{nullptr};
};