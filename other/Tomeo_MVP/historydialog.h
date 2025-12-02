#ifndef HISTORYDIALOG_H
#define HISTORYDIALOG_H

#include <QDialog>
#include <QListWidget> 
#include <QStringList>

namespace Ui {
class HistoryDialog;
}

class HistoryDialog : public QDialog
{
    Q_OBJECT

public:
    explicit HistoryDialog(const QStringList &photos, QWidget *parent = nullptr);
    ~HistoryDialog();

private slots:
    void onItemDoubleClicked(QListWidgetItem *item);

private:
    Ui::HistoryDialog *ui;
};

#endif // HISTORYDIALOG_H