#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QtCharts/QChartView>
#include <QtCharts/QLegend>
#include <QtCharts/QLineSeries>
#include <QtCharts/QCategoryAxis>

QT_BEGIN_NAMESPACE
namespace Ui {
class Widget;
}
QT_END_NAMESPACE

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();

private slots:
    void on_gov_box_currentTextChanged(const QString &arg1);

private:
    Ui::Widget *ui;
    void updateChart(double, double);
    QChart *chart;
    QMap<QString, QPointF> govCoords;

};
#endif // WIDGET_H
