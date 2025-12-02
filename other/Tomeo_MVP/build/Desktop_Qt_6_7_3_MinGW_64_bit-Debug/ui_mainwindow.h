/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.7.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout;
    QLabel *labelTitle;
    QWidget *cameraWidget;
    QLabel *labelPreview;
    QHBoxLayout *horizontalLayout;
    QSpacerItem *horizontalSpacer;
    QPushButton *btnCapture;
    QPushButton *btnHistory;
    QSpacerItem *horizontalSpacer_2;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(1000, 720);
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/images/icon.gif"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        MainWindow->setWindowIcon(icon);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        verticalLayout = new QVBoxLayout(centralwidget);
        verticalLayout->setObjectName("verticalLayout");
        labelTitle = new QLabel(centralwidget);
        labelTitle->setObjectName("labelTitle");
        QFont font;
        font.setPointSize(24);
        font.setBold(true);
        labelTitle->setFont(font);
        labelTitle->setAlignment(Qt::AlignCenter);

        verticalLayout->addWidget(labelTitle);

        cameraWidget = new QWidget(centralwidget);
        cameraWidget->setObjectName("cameraWidget");
        QSizePolicy sizePolicy(QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Expanding);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(cameraWidget->sizePolicy().hasHeightForWidth());
        cameraWidget->setSizePolicy(sizePolicy);

        verticalLayout->addWidget(cameraWidget);

        labelPreview = new QLabel(centralwidget);
        labelPreview->setObjectName("labelPreview");
        labelPreview->setMinimumSize(QSize(0, 300));
        labelPreview->setAlignment(Qt::AlignCenter);

        verticalLayout->addWidget(labelPreview);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        btnCapture = new QPushButton(centralwidget);
        btnCapture->setObjectName("btnCapture");
        btnCapture->setMinimumSize(QSize(120, 60));
        QFont font1;
        font1.setPointSize(14);
        btnCapture->setFont(font1);
        QIcon icon1;
        icon1.addFile(QString::fromUtf8(":/images/cherry-blossom.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        btnCapture->setIcon(icon1);
        btnCapture->setIconSize(QSize(48, 48));

        horizontalLayout->addWidget(btnCapture);

        btnHistory = new QPushButton(centralwidget);
        btnHistory->setObjectName("btnHistory");
        btnHistory->setMinimumSize(QSize(120, 60));
        btnHistory->setFont(font1);

        horizontalLayout->addWidget(btnHistory);

        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout->addItem(horizontalSpacer_2);


        verticalLayout->addLayout(horizontalLayout);

        MainWindow->setCentralWidget(centralwidget);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "Tomeo - \347\225\231\345\275\261", nullptr));
        labelTitle->setText(QCoreApplication::translate("MainWindow", "Tomeo - \347\225\231\345\275\261", nullptr));
        labelPreview->setStyleSheet(QCoreApplication::translate("MainWindow", "background-color: black; border: 2px solid #555;", nullptr));
        labelPreview->setText(QCoreApplication::translate("MainWindow", "\346\213\215\347\205\247\345\220\216\350\277\231\351\207\214\346\230\276\347\244\272\351\242\204\350\247\210", nullptr));
        btnCapture->setText(QCoreApplication::translate("MainWindow", "\346\213\215\347\205\247", nullptr));
        btnHistory->setText(QCoreApplication::translate("MainWindow", "\345\216\206\345\217\262\350\256\260\345\275\225", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
