#include <QCoreApplication>
#include <QSettings>
#include <QSqlDatabase>
#include <QSqlError>
#include <QDebug>

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    QSettings settings("E:/Study/Project/config/indexator.ini", QSettings::IniFormat);

    QStringList dirs = settings.value("Indexator/directories").toStringList();
    QStringList extsList = settings.value("Indexator/extensions").toStringList();
    QString exts = extsList.isEmpty()
                       ? settings.value("Indexator/extensions").toString()
                       : extsList.join(",");

    qDebug() << "Каталоги:" << dirs;
    qDebug() << "Расширения:" << exts;

    QSqlDatabase db = QSqlDatabase::addDatabase("QPSQL");
    db.setHostName(settings.value("Database/host").toString());
    db.setPort(settings.value("Database/port").toInt());
    db.setDatabaseName(settings.value("Database/database").toString());
    db.setUserName(settings.value("Database/username").toString());
    db.setPassword(settings.value("Database/password").toString());

    if (!db.open()) {
        qDebug() << "Ошибка подключения к БД:" << db.lastError().text();
        return 1;
    }
    qDebug() << "Подключение к БД успешно";

    return 0;
}