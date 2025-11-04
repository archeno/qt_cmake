#include "comm/serialchannel.h"
#include <QStringList>

SerialChannel::SerialChannel(QObject *parent)
    : ICommunicationChannel(parent), m_port(new QSerialPort(this)) {
  connect(m_port, &QSerialPort::readyRead, this, &SerialChannel::onReadyRead);
}

bool SerialChannel::open(const QString &spec) {
  QStringList parts = spec.split(',');
  if (parts.size() < 2)
    return false;
  m_port->setPortName(parts[0]);
  m_port->setBaudRate(parts[1].toInt());
  if (!m_port->open(QIODevice::ReadWrite))
    return false;
  emit connectionStatusChanged(true);
  return true;
}

void SerialChannel::close() {
  if (m_port->isOpen())
    m_port->close();
  emit connectionStatusChanged(false);
}

bool SerialChannel::send(const QByteArray &data) {
  if (!m_port->isOpen())
    return false;
  return m_port->write(data) == data.size();
}

void SerialChannel::onReadyRead() {
  const QByteArray data = m_port->readAll();
  if (!data.isEmpty())
    emit dataReceived(data);
}
