#ifndef CONFIGREADER_H
#define CONFIGREADER_H

#include <QString>
#include <QSettings>
#include <QStringList>

class ConfigReader {
public:
    static QString getStartDirectory();
    static QStringList getExtensions();
    static QString getDbHost();
    static int getDbPort();
    static QString getDbName();
    static QString getDbUsername();
    static QString getDbPassword();

private:
    static QSettings* getSettings();
};
#endif // CONFIGREADER_H
