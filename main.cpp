#include "logging/logging.h"
#include "ui/mainwindow.h"
#include <QApplication>
#include <QStyleFactory>

int main(int argc, char *argv[]) {
  QApplication a(argc, argv);

  // Set application properties
  a.setApplicationName("Qt Upper Computer");
  a.setApplicationVersion("1.0.0");
  a.setOrganizationName("Your Organization");

  // Set fusion style for modern look
  a.setStyle(QStyleFactory::create("Fusion"));

  Logging::init();
  MainWindow w;
  w.show();

  return a.exec();
}