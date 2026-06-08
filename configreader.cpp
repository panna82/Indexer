#include "configreader.h"


QSettings* ConfigReader::getSettings() {
    static QSettings settings("config.ini", QSettings::IniFormat);
    return &settings;
}

QString ConfigReader::getStartDirectory() {
    return getSettings()->value("Paths/start_directory").toString();
}

QStringList ConfigReader::getExtensions() {
    return getSettings()->value("Files/extensions").toStringList();
}

QString ConfigReader::getDbHost() {
    return getSettings()->value("Database/host").toString();
}

int ConfigReader::getDbPort() {
    return getSettings()->value("Database/port").toInt();
}

QString ConfigReader::getDbName() {
    return getSettings()->value("Database/database").toString();
}

QString ConfigReader::getDbUsername() {
    return getSettings()->value("Database/username").toString();
}

QString ConfigReader::getDbPassword() {
    return getSettings()->value("Database/password").toString();
}
