#pragma once
#include "comm/icommunicationchannel.h"
#include "parser/idataparser.h"
#include "visualization/idatasink.h"
#include <QByteArray>
#include <QObject>
#include <QVariantMap>
#include <memory>
#include <vector>

class DeviceController : public QObject {
  Q_OBJECT
public:
  explicit DeviceController(QObject *parent = nullptr);

  void setChannel(ICommunicationChannel *channel); // takes ownership
  void setParser(IDataParser *parser);             // takes ownership
  void addSink(IDataSink *sink);                   // takes ownership

  bool openChannel(const QString &spec);
  void closeChannel();
  bool sendRaw(const QByteArray &data);

signals:
  void parsedData(const QVariantMap &data);
  void channelStatusChanged(bool connected);

private slots:
  void onRawData(const QByteArray &raw);

private:
  std::unique_ptr<ICommunicationChannel> m_channel;
  std::unique_ptr<IDataParser> m_parser;
  std::vector<std::unique_ptr<IDataSink>>
      m_sinks; // moved from QList to allow move-only storage
};