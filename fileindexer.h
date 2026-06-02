#ifndef FILEINDEXER_H
#define FILEINDEXER_H

#include <QString>
#include <QDir>
#include <QFile>
#include <QTextStream>
#include <QRegularExpression>
#include <QMap>
#include <QMessageBox>
#include "mainwindow.h"


class FileIndexer {
public:
    static void indexDirectory(const QString& path);

private:
    static bool shouldProcessFile(const QString& filename);
    static QMap<QString, int> extractWordsFromFile(const QString& filepath);
};

#endif // FILEINDEXER_H
