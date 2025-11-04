#include "comm/tcpchannel.h"

TcpChannel::TcpChannel(QObject *parent)
    : ICommunicationChannel(parent), m_socket(new QTcpSocket(this)) {
  connect(m_socket, &QTcpSocket::readyRead, this, &TcpChannel::onReadyRead);
}

bool TcpChannel::open(const QString &spec) {
  const auto parts = spec.split(':');
  if (parts.size() != 2)
    return false;
  m_socket->connectToHost(parts[0], parts[1].toInt());
  if (!m_socket->waitForConnected(3000))
    return false;
  emit connectionStatusChanged(true);
  return true;
}

void TcpChannel::close() {
  if (m_socket->isOpen())
    m_socket->close();
  emit connectionStatusChanged(false);
}

bool TcpChannel::send(const QByteArray &data) {
  if (m_socket->state() != QAbstractSocket::ConnectedState)
    return false;
  return m_socket->write(data) == data.size();
}

void TcpChannel::onReadyRead() {
  const QByteArray data = m_socket->readAll();
  if (!data.isEmpty())
    emit dataReceived(data);
}
