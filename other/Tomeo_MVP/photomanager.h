#ifndef PHOTOMANAGER_H
#define PHOTOMANAGER_H

#include <QObject>
#include <QStringList>

class PhotoManager : public QObject
{
    Q_OBJECT
public:
    explicit PhotoManager(QObject *parent = nullptr);

    void addPhoto(const QString &filePath);
    QStringList photoList() const { return m_photoList; }

private:
    QStringList m_photoList;
};

#endif // PHOTOMANAGER_H