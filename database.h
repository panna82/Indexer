#ifndef DATABASE_H
#define DATABASE_H

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QMap>
#include <QMessageBox>

//#include "mainwindow.h"

class Database {
public:
    static bool connect();
   // void connect();
    static void createTables();
    static void insertFile(const QString& filename, const QMap<QString, int>& wordCounts);

//signals:
 //   void sig_SendMessageConnection(QString);


private:
    static QSqlDatabase db;
     //QSqlDatabase* db;
     QMessageBox* msg;
};

#endif // DATABASE_H
