#pragma once

#include <QWidget>

class QTextEdit;
class QPushButton;

class MainWindow final : public QWidget
{
public:
    explicit MainWindow(QWidget *parent = nullptr);
private:
    void setupUi();
    void checkEnvironment();
    void showAbout();
    void report(const QString &line);
    QPushButton *m_check = nullptr;
    QPushButton *m_about = nullptr;
    QTextEdit *m_report = nullptr;
};
