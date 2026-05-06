// mainwindow.cpp
// Resume: signals & slots, event-driven, long-running tasks off UI thread

#include "mainwindow.h"

MainWindow::MainWindow()
{
    // Build the UI
    setWindowTitle("Sensor Monitor");
    resize(420, 260);

    // - Main Container -
    auto* central = new QWidget();
    setCentralWidget(central);

    auto* mainLayout = new QVBoxLayout(central);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(15);

    // - Title -
    auto* title = new QLabel("Sensor Monitor");
    title->setAlignment(Qt::AlignCenter);
    title->setStyleSheet(
        "font-size: 22px; font-weight: bold; color: #ffffff;"
        );

    // - Status Label -
    m_label = new QLabel("Not Connected");
    m_label->setAlignment(Qt::AlignCenter);
    m_label->setStyleSheet(
        "font-size: 16px; color: #ff6b6b;"
        );

    // - Data Display -
    m_dataLabel = new QLabel("-- °C    |    -- %");
    m_dataLabel->setAlignment(Qt::AlignCenter);
    m_dataLabel->setStyleSheet(
        "font-size: 26px; font-weight: bold; color: #4dd0e1;"
        );

    // - Connect Button -
    auto* btn = new QPushButton("Connect");
    btn->setCursor(Qt::PointingHandCursor);
    btn->setFixedHeight(40);
    btn->setStyleSheet(
        "QPushButton {"
        " background-color: #4dd0e1;"
        " color: #1e1e1e;"
        " border-radius: 8px;"
        " font-size: 16px;"
        " font-weight: bold;"
        "}"
        "QPushButton:hover {"
        " background-color: #26c6da;"
        "}"
        "QPushButton:pressed {"
        " background-color: #00acc1;"
        "}"
        );

    // - Card Container -
    auto* card = new QWidget();
    card->setStyleSheet(
        "background-color: #2b2b2b;"
        "border-radius: 12px;"
        );

    auto* cardLayout = new QVBoxLayout(card);
    cardLayout->setSpacing(12);
    cardLayout->setContentsMargins(15, 15, 15, 15);

    cardLayout->addWidget(title);
    cardLayout->addWidget(m_label);
    cardLayout->addWidget(m_dataLabel);
    cardLayout->addWidget(btn);

    mainLayout->addWidget(card);

    // - Window Background -
    central->setStyleSheet("background-color: #1e1e1e;");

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
    // connect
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
        m_dataLabel->setText(
            QString("-- °C    |    -- %")
                .arg(temp, 0, 'f', 1).arg(hum, 0, 'f', 1)
            );
    }
}
