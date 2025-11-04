#pragma once
#include "comm/icommunicationchannel.h"
#include <QTcpSocket>

class TcpChannel : public ICommunicationChannel {
  Q_OBJECT
public:
  explicit TcpChannel(QObject *parent = nullptr);
  bool open(const QString &spec) override; // host:port
  void close() override;
  bool send(const QByteArray &data) override;
  QString name() const override { return "TCP"; }
private slots:
  void onReadyRead();

private:
  QTcpSocket *m_socket{nullptr};
};