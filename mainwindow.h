#ifndef MAINWINDOW_H
#define MAINWINDOW_H

// mainwindow.h
// Resume: signals & slots, event-driven architecture, responsive UI

#pragma once
#include <QMainWindow>
#include <QTcpSocket>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

class MainWindow : public QMainWindow
{
    Q_OBJECT  // enables Qt signals & slots

public:
    MainWindow();

    // Slots = functions Qt calls automatically when a signal fires
    // (resume bullet: signals & slots to handle user interactions)
private slots:
    void onConnectClicked();  // fired by button click
    void onDataReceived();    // fired by incoming TCP data

private:
    QTcpSocket* m_socket;
    QLabel*     m_label;
    QLabel*     m_dataLabel;
    QByteArray  m_buffer;
};
#endif // MAINWINDOW_H
