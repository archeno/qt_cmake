#pragma once
#include <QByteArray>
#include <QObject>
#include <QString>

// Abstraction for a communication channel (Serial / TCP / CAN)
class ICommunicationChannel : public QObject {
  Q_OBJECT
public:
  explicit ICommunicationChannel(QObject *parent = nullptr) : QObject(parent) {}
  ~ICommunicationChannel() override = default;

  virtual bool open(const QString &spec) = 0; // spec format depends on channel
  virtual void close() = 0;
  virtual bool send(const QByteArray &data) = 0;
  virtual QString name() const = 0;

signals:
  void dataReceived(const QByteArray &payload);
  void connectionStatusChanged(bool connected);
};

enum class CommType { Serial, Tcp, Can };

QString commTypeToString(CommType t);
CommType commTypeFromIndex(int idx);