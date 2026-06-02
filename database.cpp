#include "database.h"
#include "configreader.h"
#include <QSqlError>
#include <QDebug>

QSqlDatabase Database::db;

bool Database::connect() {
//void Database::connect() {
    db = QSqlDatabase::addDatabase("QPSQL");
    db.setHostName(ConfigReader::getDbHost());
    db.setPort(ConfigReader::getDbPort());
    db.setDatabaseName(ConfigReader::getDbName());
    db.setUserName(ConfigReader::getDbUsername());
    db.setPassword(ConfigReader::getDbPassword());

    bool status;
    QString message;

    if (!db.open()) {
       // message = "Connection with database failed" + db.lastError().text();
        //QMessageBox::information(nullptr, "Error", "Connection with database failed" + db.lastError().text());
        //qDebug() << "Error: connection with database failed" << db.lastError().text();
       // return false;
        status = false;
    }
    qDebug() << "Connected to database successfully";
    message ="Connected to database successfully";
    //QMessageBox::information(nullptr, "Message", "Connected to database successfully");
    return true;
    status = true;

    //emit sig_SendMessageConnection(message);
    return status;
}

void Database::createTables() {
    QSqlQuery query;

    // Таблица файлов
    query.exec("CREATE TABLE IF NOT EXISTS files ("
               "id SERIAL PRIMARY KEY, "
               "filename VARCHAR(255) UNIQUE NOT NULL)");

    // Таблица слов
    query.exec("CREATE TABLE IF NOT EXISTS words ("
               "id SERIAL PRIMARY KEY, "
               "word VARCHAR(100) UNIQUE NOT NULL)");

    // Таблица связей с количеством вхождений
    query.exec("CREATE TABLE IF NOT EXISTS file_words ("
               "file_id INTEGER REFERENCES files(id), "
               "word_id INTEGER REFERENCES words(id), "
               "count INTEGER NOT NULL, "
               "PRIMARY KEY (file_id, word_id))");
}

void Database::insertFile(const QString& filename, const QMap<QString, int>& wordCounts) {
    QSqlQuery query;

    // Вставляем файл
    query.prepare("INSERT INTO files (filename) VALUES (?) ON CONFLICT (filename) DO NOTHING");
    query.addBindValue(filename);
    if (!query.exec()) {
        //QMessageBox::information(nullptr, "Error", "Error inserting file:" + query.lastError().text());
        qDebug() << "Error inserting file:" << query.lastError().text();
        return;
    }

    // Получаем ID файла
    query.exec("SELECT id FROM files WHERE filename = '" + filename + "'");
    int fileId = -1;
    if (query.next()) {
        fileId = query.value(0).toInt();
    }

    if (fileId == -1) return;

    // Вставляем слова и связи
    foreach (const QString& word, wordCounts.keys()) {
        // Вставляем слово
        query.prepare("INSERT INTO words (word) VALUES (?) ON CONFLICT (word) DO NOTHING");
        query.addBindValue(word);
        query.exec();

        // Получаем ID слова
        query.exec("SELECT id FROM words WHERE word = '" + word + "'");
        int wordId = -1;
        if (query.next()) {
            wordId = query.value(0).toInt();
        }

        if (wordId != -1) {
            // Вставляем связь
            query.prepare("INSERT INTO file_words (file_id, word_id, count) "
                          "VALUES (?, ?, ?) ON CONFLICT (file_id, word_id) "
                          "DO UPDATE SET count = EXCLUDED.count");
            query.addBindValue(fileId);
            query.addBindValue(wordId);
            query.addBindValue(wordCounts[word]);
            query.exec();
        }
    }
}
