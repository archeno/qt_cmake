#include "config/appconfig.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>

bool AppConfig::load(const QString &filePath) {
  QFile f(filePath);
  if (!f.exists()) {
    m_error = QStringLiteral("Config file not found: %1").arg(filePath);
    return false;
  }
  if (!f.open(QIODevice::ReadOnly)) {
    m_error = QStringLiteral("Cannot open config: %1").arg(f.errorString());
    return false;
  }
  const auto doc = QJsonDocument::fromJson(f.readAll());
  if (!doc.isObject()) {
    m_error = QStringLiteral("Invalid JSON root");
    return false;
  }
  m_values = doc.object().toVariantMap();
  return true;
}

QVariant AppConfig::value(const QString &key, const QVariant &def) const {
  return m_values.value(key, def);
}
