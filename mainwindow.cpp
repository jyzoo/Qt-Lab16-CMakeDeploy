#include "mainwindow.h"
#include "ui_aboutdialog.h"

#include <QCoreApplication>
#include <QDialog>
#include <QFile>
#include <QHBoxLayout>
#include <QIcon>
#include <QLibraryInfo>
#include <QNetworkAccessManager>
#include <QPushButton>
#include <QSslSocket>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QTextEdit>
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget *parent) : QWidget(parent)
{
    setupUi();
    report(QStringLiteral("Нажмите «Проверить окружение», чтобы получить отчёт о развёртывании."));
}

void MainWindow::setupUi()
{
    setWindowTitle(QStringLiteral("DeployDemo — проверка Qt-дистрибутива"));
    resize(780, 600);
    auto *root = new QVBoxLayout(this);
    auto *buttons = new QHBoxLayout;
    m_check = new QPushButton(QStringLiteral("Проверить окружение"), this);
    m_check->setObjectName(QStringLiteral("checkEnvironmentButton"));
    m_about = new QPushButton(QStringLiteral("О программе"), this);
    buttons->addWidget(m_check); buttons->addWidget(m_about); buttons->addStretch();
    root->addLayout(buttons);
    m_report = new QTextEdit(this); m_report->setObjectName(QStringLiteral("diagnosticReport"));
    m_report->setReadOnly(true); root->addWidget(m_report, 1);
    connect(m_check, &QPushButton::clicked, this, [this] { checkEnvironment(); });
    connect(m_about, &QPushButton::clicked, this, [this] { showAbout(); });
}

void MainWindow::report(const QString &line) { m_report->append(line); }

void MainWindow::checkEnvironment()
{
    m_report->clear();
    report(QStringLiteral("Qt runtime: %1").arg(QString::fromLatin1(qVersion())));
    report(QStringLiteral("Qt build: %1").arg(QStringLiteral(QT_VERSION_STR)));
    report(QStringLiteral("Режим: %1").arg(
#ifdef QT_NO_DEBUG
        QStringLiteral("Release")
#else
        QStringLiteral("Debug")
#endif
    ));
    report(QStringLiteral("Каталог приложения: %1").arg(QCoreApplication::applicationDirPath()));
    report(QStringLiteral("Путь поиска плагинов: %1").arg(QCoreApplication::libraryPaths().join(QStringLiteral("; "))));
    report(QStringLiteral("Путь плагинов из Qt: %1").arg(QLibraryInfo::path(QLibraryInfo::PluginsPath)));

    const QStringList drivers = QSqlDatabase::drivers();
    report(QStringLiteral("Драйверы баз данных: %1").arg(drivers.isEmpty() ? QStringLiteral("нет") : drivers.join(QStringLiteral(", "))));
    if (!QSqlDatabase::isDriverAvailable(QStringLiteral("QSQLITE"))) {
        report(QStringLiteral("ОТКАЗ: драйвер SQLite не найден; проверьте plugins/sqldrivers."));
    } else {
        int rows = -1;
        QString dbError;
        {
            QSqlDatabase db = QSqlDatabase::addDatabase(QStringLiteral("QSQLITE"), QStringLiteral("deploy_check"));
            db.setDatabaseName(QStringLiteral(":memory:"));
            if (!db.open()) dbError = db.lastError().text();
            else {
                QSqlQuery query(db);
                if (!query.exec(QStringLiteral("CREATE TABLE probe (id INTEGER PRIMARY KEY, value TEXT)"))) dbError = query.lastError().text();
                else if (!query.exec(QStringLiteral("INSERT INTO probe (value) VALUES ('first'), ('second')"))) dbError = query.lastError().text();
                else if (!query.exec(QStringLiteral("SELECT COUNT(*) FROM probe")) || !query.next()) dbError = query.lastError().text();
                else rows = query.value(0).toInt();
                db.close();
            }
        }
        QSqlDatabase::removeDatabase(QStringLiteral("deploy_check"));
        if (rows == 2) report(QStringLiteral("SQLite работает; строк в тестовой таблице: 2"));
        else report(QStringLiteral("ОТКАЗ SQLite: %1").arg(dbError));
    }

    report(QStringLiteral("TLS поддерживается: %1").arg(QSslSocket::supportsSsl() ? QStringLiteral("да") : QStringLiteral("НЕТ")));
    report(QStringLiteral("Версия TLS-библиотеки: %1").arg(QSslSocket::sslLibraryVersionString().isEmpty()
        ? QStringLiteral("не указана платформенным backend") : QSslSocket::sslLibraryVersionString()));
    QNetworkAccessManager manager;
    const QStringList schemes = manager.supportedSchemes();
    report(QStringLiteral("Сетевые схемы: %1").arg(schemes.join(QStringLiteral(", "))));
    report(QStringLiteral("HTTPS доступен: %1").arg(schemes.contains(QStringLiteral("https")) ? QStringLiteral("да") : QStringLiteral("НЕТ")));

    const QIcon icon(QStringLiteral(":/icons/app.svg"));
    report(QStringLiteral("SVG-значок из ресурсов: %1").arg(icon.isNull() ? QStringLiteral("ОТСУТСТВУЕТ — нужен ресурс или SVG imageformat plugin") : QStringLiteral("загружен")));
    QFile about(QStringLiteral(":/text/about.txt"));
    if (about.open(QIODevice::ReadOnly | QIODevice::Text)) {
        const QByteArray bytes = about.readAll();
        report(QStringLiteral("Текст о программе: доступен, %1 байт").arg(bytes.size()));
    } else report(QStringLiteral("ОТКАЗ: :/text/about.txt не найден — проверьте этап компиляции ресурсов."));
}

void MainWindow::showAbout()
{
    QDialog dialog(this);
    Ui::AboutDialog ui;
    ui.setupUi(&dialog);
    QFile file(QStringLiteral(":/text/about.txt"));
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) ui.textLabel->setText(QString::fromUtf8(file.readAll()));
    else ui.textLabel->setText(QStringLiteral("Не удалось прочитать встроенный текст."));
    connect(ui.closeButton, &QPushButton::clicked, &dialog, &QDialog::accept);
    dialog.exec();
}
