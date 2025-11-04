#include "parser/idataparser.h"
#include <QString>
#include <QStringList>

class SimpleDelimitedParser : public IDataParser {
public:
  explicit SimpleDelimitedParser(QObject *parent = nullptr)
      : IDataParser(parent) {}
  QVariantMap parse(const QByteArray &data) override {
    QVariantMap map;
    const QString str = QString::fromUtf8(data);
    const QStringList parts = str.split(',');
    // Example mapping
    if (parts.size() > 0)
      map["field0"] = parts.at(0);
    if (parts.size() > 1)
      map["field1"] = parts.at(1);
    if (parts.size() > 2)
      map["field2"] = parts.at(2);
    return map;
  }
};

// Factory function for this parser
extern "C" IDataParser *createSimpleDelimitedParser(QObject *parent) {
  return new SimpleDelimitedParser(parent);
}
