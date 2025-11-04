#include "ui/mainwindow.h"
#include "logging/logging.h"

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
  buildUi();
  setupController();
}

void MainWindow::buildUi() {
  m_central = new QWidget(this);
  setCentralWidget(m_central);
  m_mainLayout = new QVBoxLayout(m_central);

  // Comm selection
  auto commLayout = new QHBoxLayout();
  commLayout->addWidget(new QLabel("Comm Type:"));
  m_commType = new QComboBox();
  m_commType->addItem("Serial", static_cast<int>(CommType::Serial));
  m_commType->addItem("TCP", static_cast<int>(CommType::Tcp));
  m_commType->addItem("CAN", static_cast<int>(CommType::Can));
  commLayout->addWidget(m_commType);
  m_mainLayout->addLayout(commLayout);

  // Spec
  auto specLayout = new QHBoxLayout();
  specLayout->addWidget(new QLabel("Spec:"));
  m_specEdit = new QLineEdit("COM1,9600");
  specLayout->addWidget(m_specEdit);
  m_mainLayout->addLayout(specLayout);

  // Connect button
  m_connectBtn = new QPushButton("Connect");
  connect(m_connectBtn, &QPushButton::clicked, this,
          &MainWindow::onConnectClicked);
  m_mainLayout->addWidget(m_connectBtn);

  // Send area
  auto sendLayout = new QHBoxLayout();
  sendLayout->addWidget(new QLabel("Send:"));
  m_sendEdit = new QLineEdit();
  m_sendBtn = new QPushButton("Send");
  connect(m_sendBtn, &QPushButton::clicked, this, &MainWindow::onSendClicked);
  sendLayout->addWidget(m_sendEdit);
  sendLayout->addWidget(m_sendBtn);
  m_mainLayout->addLayout(sendLayout);

  // Received display
  m_recvEdit = new QTextEdit();
  m_recvEdit->setReadOnly(true);
  m_mainLayout->addWidget(m_recvEdit);

  // Status
  m_statusLabel = new QLabel("Disconnected");
  m_mainLayout->addWidget(m_statusLabel);

  // Placeholder for chart
  m_chartVis = new ChartVisualizer(this);
  m_mainLayout->addWidget(m_chartVis->view());

  resize(900, 650);
  setWindowTitle("Qt Upper Computer (Layered)");
}

void MainWindow::setupController() {
  m_controller = new DeviceController(this);
  connect(m_controller, &DeviceController::parsedData, this,
          &MainWindow::onParsed);
  connect(m_controller, &DeviceController::channelStatusChanged, this,
          &MainWindow::onStatusChanged);

  // Parser
  m_parser = createSimpleDelimitedParser(m_controller);
  m_controller->setParser(m_parser);

  // Sink already created (chart)
  m_controller->addSink(m_chartVis);
}

void MainWindow::onConnectClicked() {
  if (!m_connected) {
    const int idx = m_commType->currentData().toInt();
    const CommType type = commTypeFromIndex(idx);
    auto *channel = CommunicationFactory::create(type, m_controller);
    m_controller->setChannel(channel);
    if (m_controller->openChannel(m_specEdit->text())) {
      qCInfo(logService) << "Channel opened";
    } else {
      qCWarning(logService) << "Failed to open channel";
    }
  } else {
    m_controller->closeChannel();
  }
}

void MainWindow::onSendClicked() {
  const QByteArray data = m_sendEdit->text().toUtf8();
  if (!data.isEmpty()) {
    if (!m_controller->sendRaw(data)) {
      qCWarning(logComm) << "Send failed";
    }
  }
}

void MainWindow::onParsed(const QVariantMap &data) {
  // Append simple formatted line
  QStringList kv;
  for (auto it = data.begin(); it != data.end(); ++it) {
    kv << QString("%1=%2").arg(it.key(), it.value().toString());
  }
  m_recvEdit->append(kv.join(", "));
}

void MainWindow::onStatusChanged(bool connected) {
  m_connected = connected;
  m_statusLabel->setText(connected ? "Connected" : "Disconnected");
  m_connectBtn->setText(connected ? "Disconnect" : "Connect");
}
