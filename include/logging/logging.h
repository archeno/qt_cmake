#pragma once
#include <QLoggingCategory>
#include <QString>

Q_DECLARE_LOGGING_CATEGORY(logComm)
Q_DECLARE_LOGGING_CATEGORY(logParser)
Q_DECLARE_LOGGING_CATEGORY(logVis)
Q_DECLARE_LOGGING_CATEGORY(logService)
Q_DECLARE_LOGGING_CATEGORY(logConfig)

namespace Logging {
void init(const QString &pattern = QString());
}
