#pragma once
#include "comm/communicationfactory.h"
#include "parser/simpledelimitedparser_factory.h"
#include "service/devicecontroller.h"
#include "visualization/chartvisualizer.h"
#include <QComboBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMainWindow>
#include <QPushButton>
#include <QTextEdit>
#include <QTimer>
#include <QVBoxLayout>

class MainWindow : public QMainWindow {
  Q_OBJECT
public:
  explicit MainWindow(QWidget *parent = nullptr);
  ~MainWindow() override = default;
private slots:
  void onConnectClicked();
  void onSendClicked();
  void onParsed(const QVariantMap &data);
  void onStatusChanged(bool connected);

private:
  void buildUi();
  void setupController();

  DeviceController *m_controller{nullptr};
  IDataParser *m_parser{nullptr};
  ChartVisualizer *m_chartVis{nullptr};

  bool m_connected{false};

  // UI widgets
  QComboBox *m_commType{nullptr};
  QLineEdit *m_specEdit{nullptr};
  QPushButton *m_connectBtn{nullptr};
  QLineEdit *m_sendEdit{nullptr};
  QPushButton *m_sendBtn{nullptr};
  QTextEdit *m_recvEdit{nullptr};
  QLabel *m_statusLabel{nullptr};
  QWidget *m_central{nullptr};
  QVBoxLayout *m_mainLayout{nullptr};
};
