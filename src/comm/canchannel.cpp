#include "comm/canchannel.h"

CanChannel::CanChannel(QObject *parent) : ICommunicationChannel(parent) {}

bool CanChannel::open(const QString &spec) {
  QString plugin = "socketcan"; // adapt per platform
  auto inst = QCanBus::instance();
  if (!inst)
    return false;
  if (m_dev) {
    delete m_dev;
    m_dev = nullptr;
  }
  m_dev = inst->createDevice(plugin, spec);
  if (!m_dev)
    return false;
  if (!m_dev->connectDevice())
    return false;
  connect(m_dev, &QCanBusDevice::framesReceived, this,
          &CanChannel::onFramesReceived);
  emit connectionStatusChanged(true);
  return true;
}

void CanChannel::close() {
  if (m_dev) {
    m_dev->disconnectDevice();
    m_dev->deleteLater();
    m_dev = nullptr;
  }
  emit connectionStatusChanged(false);
}

bool CanChannel::send(const QByteArray &data) {
  if (!m_dev || m_dev->state() != QCanBusDevice::ConnectedState)
    return false;
  QCanBusFrame frame(0x123, data);
  return m_dev->writeFrame(frame);
}

void CanChannel::onFramesReceived() {
  if (!m_dev)
    return;
  while (m_dev->framesAvailable()) {
    const QCanBusFrame frame = m_dev->readFrame();
    emit dataReceived(frame.payload());
  }
}
