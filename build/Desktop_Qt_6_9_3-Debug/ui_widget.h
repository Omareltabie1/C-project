/********************************************************************************
** Form generated from reading UI file 'widget.ui'
**
** Created by: Qt User Interface Compiler version 6.9.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_WIDGET_H
#define UI_WIDGET_H

#include <QtCharts/QChartView>
#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Widget
{
public:
    QChartView *chartview;
    QLabel *choose_gov;
    QComboBox *gov_box;

    void setupUi(QWidget *Widget)
    {
        if (Widget->objectName().isEmpty())
            Widget->setObjectName("Widget");
        Widget->resize(800, 600);
        Widget->setCursor(QCursor(Qt::CursorShape::ArrowCursor));
        chartview = new QChartView(Widget);
        chartview->setObjectName("chartview");
        chartview->setGeometry(QRect(10, 90, 781, 481));
        choose_gov = new QLabel(Widget);
        choose_gov->setObjectName("choose_gov");
        choose_gov->setGeometry(QRect(160, 10, 201, 41));
        QFont font;
        font.setPointSize(15);
        choose_gov->setFont(font);
        gov_box = new QComboBox(Widget);
        gov_box->setObjectName("gov_box");
        gov_box->setGeometry(QRect(380, 20, 131, 21));

        retranslateUi(Widget);

        QMetaObject::connectSlotsByName(Widget);
    } // setupUi

    void retranslateUi(QWidget *Widget)
    {
        Widget->setWindowTitle(QCoreApplication::translate("Widget", "Widget", nullptr));
        choose_gov->setText(QCoreApplication::translate("Widget", "Choose a governorate: ", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Widget: public Ui_Widget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_WIDGET_H
