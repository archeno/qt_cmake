#include "service/devicecontroller.h"
#include "logging/logging.h"
#include <QMetaObject>

DeviceController::DeviceController(QObject *parent) : QObject(parent) {}

void DeviceController::setChannel(ICommunicationChannel *channel) {
  if (m_channel) {
    m_channel->disconnect(this);
  }
  m_channel.reset(channel);
  if (m_channel) {
    connect(m_channel.get(), &ICommunicationChannel::dataReceived, this,
            &DeviceController::onRawData);
    connect(m_channel.get(), &ICommunicationChannel::connectionStatusChanged,
            this, &DeviceController::channelStatusChanged);
  }
}

void DeviceController::setParser(IDataParser *parser) {
  m_parser.reset(parser);
}

void DeviceController::addSink(IDataSink *sink) {
  m_sinks.emplace_back(sink);
  connect(this, &DeviceController::parsedData, sink, &IDataSink::onData);
}

bool DeviceController::openChannel(const QString &spec) {
  if (!m_channel)
    return false;
  return m_channel->open(spec);
}

void DeviceController::closeChannel() {
  if (m_channel)
    m_channel->close();
}

bool DeviceController::sendRaw(const QByteArray &data) {
  if (!m_channel)
    return false;
  return m_channel->send(data);
}

void DeviceController::onRawData(const QByteArray &raw) {
  QVariantMap parsed;
  if (m_parser) {
    parsed = m_parser->parse(raw);
    if (!parsed.isEmpty())
      emit parsedData(parsed);
  }
}
