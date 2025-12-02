/********************************************************************************
** Form generated from reading UI file 'historydialog.ui'
**
** Created by: Qt User Interface Compiler version 6.7.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_HISTORYDIALOG_H
#define UI_HISTORYDIALOG_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QAbstractButton>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_HistoryDialog
{
public:
    QVBoxLayout *verticalLayout;
    QListWidget *listWidget;
    QDialogButtonBox *buttonBox;

    void setupUi(QDialog *HistoryDialog)
    {
        if (HistoryDialog->objectName().isEmpty())
            HistoryDialog->setObjectName("HistoryDialog");
        HistoryDialog->resize(900, 600);
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/images/icon.gif"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        HistoryDialog->setWindowIcon(icon);
        verticalLayout = new QVBoxLayout(HistoryDialog);
        verticalLayout->setObjectName("verticalLayout");
        listWidget = new QListWidget(HistoryDialog);
        listWidget->setObjectName("listWidget");
        listWidget->setIconSize(QSize(140, 140));
        listWidget->setViewMode(QListView::IconMode);
        listWidget->setResizeMode(QListView::Adjust);
        listWidget->setGridSize(QSize(160, 160));

        verticalLayout->addWidget(listWidget);

        buttonBox = new QDialogButtonBox(HistoryDialog);
        buttonBox->setObjectName("buttonBox");
        buttonBox->setStandardButtons(QDialogButtonBox::Close);

        verticalLayout->addWidget(buttonBox);


        retranslateUi(HistoryDialog);
        QObject::connect(buttonBox, &QDialogButtonBox::rejected, HistoryDialog, qOverload<>(&QDialog::reject));

        QMetaObject::connectSlotsByName(HistoryDialog);
    } // setupUi

    void retranslateUi(QDialog *HistoryDialog)
    {
        HistoryDialog->setWindowTitle(QCoreApplication::translate("HistoryDialog", "\345\216\206\345\217\262\347\205\247\347\211\207 - Tomeo", nullptr));
    } // retranslateUi

};

namespace Ui {
    class HistoryDialog: public Ui_HistoryDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_HISTORYDIALOG_H
