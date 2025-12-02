#include "photomanager.h"
#include <QSettings>
#include <QStandardPaths>

PhotoManager::PhotoManager(QObject *parent)
    : QObject(parent)
{
    QSettings settings("Tomeo", "History");
    m_photoList = settings.value("photos", QStringList()).toStringList();
}

void PhotoManager::addPhoto(const QString &filePath)
{
    if (!m_photoList.contains(filePath)) {
        m_photoList.prepend(filePath);
        if (m_photoList.size() > 100)
            m_photoList.removeLast();

        QSettings settings("Tomeo", "History");
        settings.setValue("photos", m_photoList);
    }
}