#pragma once
#include <QByteArray>
#include <QObject>
#include <QVariantMap>

class IDataParser : public QObject {
  Q_OBJECT
public:
  explicit IDataParser(QObject *parent = nullptr) : QObject(parent) {}
  ~IDataParser() override = default;

  virtual QVariantMap
  parse(const QByteArray &data) = 0; // return key/value data
};