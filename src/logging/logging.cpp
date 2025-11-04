#include "logging/logging.h"
#include <QDateTime>
#include <QDebug>
#include <QLoggingCategory>

Q_LOGGING_CATEGORY(logComm, "app.comm")
Q_LOGGING_CATEGORY(logParser, "app.parser")
Q_LOGGING_CATEGORY(logVis, "app.visualization")
Q_LOGGING_CATEGORY(logService, "app.service")
Q_LOGGING_CATEGORY(logConfig, "app.config")

namespace Logging {
void init(const QString &pattern) {
  if (!pattern.isEmpty()) {
    qSetMessagePattern(pattern);
  } else {
    qSetMessagePattern(
        "%{time yyyy-MM-dd HH:mm:ss.zzz} [%{category}] %{type} %{message}");
  }
  qCInfo(logConfig) << "Logging initialized";
}
} // namespace Logging
