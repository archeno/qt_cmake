#pragma once
#include <QObject>
#include <QVariantMap>

class IDataSink : public QObject {
  Q_OBJECT
public:
  explicit IDataSink(QObject *parent = nullptr) : QObject(parent) {}
  ~IDataSink() override = default;

public slots:
  virtual void onData(const QVariantMap &data) = 0;
};