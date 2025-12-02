#include "historydialog.h"
#include "ui_historydialog.h"
#include <QListWidgetItem>
#include <QDesktopServices>
#include <QUrl>
#include <QDir>
#include <QIcon>

HistoryDialog::HistoryDialog(const QStringList &photos, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::HistoryDialog)
{
    ui->setupUi(this);
    setWindowTitle(tr("历史照片 - Tomeo"));

    for (const QString &path : photos) {
        QListWidgetItem *item = new QListWidgetItem;
        item->setText(QDir::toNativeSeparators(path));
        item->setToolTip(path);
        item->setIcon(QIcon(path));
        ui->listWidget->addItem(item);
    }

    connect(ui->listWidget, &QListWidget::itemDoubleClicked,
            this, &HistoryDialog::onItemDoubleClicked);
}

HistoryDialog::~HistoryDialog()
{
    delete ui;
}

void HistoryDialog::onItemDoubleClicked(QListWidgetItem *item)
{
    QDesktopServices::openUrl(QUrl::fromLocalFile(item->toolTip()));
}