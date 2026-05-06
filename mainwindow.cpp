// mainwindow.cpp
// Resume: signals & slots, event-driven, long-running tasks off UI thread

#include "mainwindow.h"

MainWindow::MainWindow()
{
    // Build the UI
    auto* btn = new QPushButton("Connect");
    m_label   = new QLabel("Not connected");
    m_label->setAlignment(Qt::AlignCenter);
    m_label->setStyleSheet("font-size: 20px;");

    auto* layout = new QVBoxLayout();
    layout->addWidget(btn);
    layout->addWidget(m_label);

    auto* central = new QWidget();
    central->setLayout(layout);
    setCentralWidget(central);
    setWindowTitle("Sensor Monitor");
    resize(320, 140);

    // QTcpSocket is non-blocking, data arrives via signal, never
    // freezing the UI thread (resume: long-running tasks off main loop)
    m_socket = new QTcpSocket(this);

    // Signals & Slots: wire events to handlers
    // (resume: signals & slots to handle user interactions)
    connect(btn,      &QPushButton::clicked,      this, &MainWindow::onConnectClicked);
    connect(m_socket, &QTcpSocket::readyRead,     this, &MainWindow::onDataReceived);
    connect(m_socket, &QTcpSocket::connected,     [this]{ m_label->setText("Connected...");  m_label->setStyleSheet("color: #4caf50; font-size: 16px;"); });
    connect(m_socket, &QTcpSocket::disconnected,  [this]{ m_label->setText("Disconnected"); m_label->setStyleSheet("color: #ff6b6b; font-size: 16px;"); });
}

void MainWindow::onConnectClicked()
{
    // connect-send-receive flow: this is the CONNECT step
    m_socket->connectToHost("127.0.0.1", 9000);
}

void MainWindow::onDataReceived()
{
    // RECEIVE step — accumulate bytes until we have a full line
    m_buffer += m_socket->readAll();

    while (m_buffer.contains('\n')) {
        int     i    = m_buffer.indexOf('\n');
        QString line = m_buffer.left(i).trimmed();
        m_buffer.remove(0, i + 1);

        // Parse "TEMP:22.00,HUM:55.00" and update the label
        double temp = 0, hum = 0;
        for (const QString& part : line.split(',')) {
            if (part.startsWith("TEMP:")) temp = part.mid(5).toDouble();
            if (part.startsWith("HUM:"))  hum  = part.mid(4).toDouble();
        }
        m_label->setText(
            QString("Temp: %1°C     Hum: %2%")
                .arg(temp, 0, 'f', 1).arg(hum, 0, 'f', 1)
            );
    }
}
