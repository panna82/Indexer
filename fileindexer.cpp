#include "fileindexer.h"
#include "database.h"
#include "configreader.h"
#include <QDebug>
#include <QMessageBox>

void FileIndexer::indexDirectory(const QString& path) {
    QDir dir(path);
    QFileInfoList entries = dir.entryInfoList(QDir::Dirs | QDir::Files | QDir::NoDotAndDotDot);

    foreach (const QFileInfo& entry, entries) {
        if (entry.isDir()) {
            // Рекурсивный обход поддиректорий
            indexDirectory(entry.absoluteFilePath());
        } else  if (shouldProcessFile(entry.fileName()))
        {
            // Обрабатываем файл
            QMap<QString, int> wordCounts = extractWordsFromFile(entry.absoluteFilePath());
            Database::insertFile(entry.absoluteFilePath(), wordCounts);
            //QMessageBox::information(nullptr, "Message", "Indexed:" + entry.fileName());
            qDebug() << "Indexed:" << entry.fileName();
        }
    }
}

bool FileIndexer::shouldProcessFile(const QString& filename) {
    QString extension = QFileInfo(filename).suffix();
    QStringList validExtensions = ConfigReader::getExtensions();

    foreach (const QString& ext, validExtensions) {
        if (ext.startsWith('.')) {
            if (extension == ext.mid(1)) return true;
        } else {
            if (extension == ext) return true;
        }
    }
    return false;
}

QMap<QString, int> FileIndexer::extractWordsFromFile(const QString& filepath) {
    QMap<QString, int> wordCounts;
    QFile file(filepath);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        //QMessageBox::information(nullptr, "Error", "Cannot open file:" + filepath);
        qDebug() << "Cannot open file:" << filepath;
        return wordCounts;
    }

    QTextStream in(&file);
    QRegularExpression wordRegex("\\b[a-zA-Zа-яА-Я]+\\b");

    while (!in.atEnd()) {
        QString line = in.readLine();
        QRegularExpressionMatchIterator iterator = wordRegex.globalMatch(line);

        while (iterator.hasNext()) {
            QRegularExpressionMatch match = iterator.next();
            if (match.captured(0).length()>2 and match.captured(0).length()<32)
            {
                QString word = match.captured(0).toLower();
                wordCounts[word]++;
            }
        }
    }

    file.close();
    return wordCounts;
}
