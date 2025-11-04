#pragma once
#include <QString>
#include <QVariant>
#include <QVariantMap>

class AppConfig {
public:
  bool load(const QString &filePath);
  QVariant value(const QString &key, const QVariant &def = {}) const;

  QString lastError() const { return m_error; }

private:
  QVariantMap m_values;
  QString m_error;
};