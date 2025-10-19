#include "widget.h"
#include "ui_widget.h"
#include "widget.h"
#include <iostream>
#include <curl/curl.h>
#include "rapidjson/document.h"
#include "rapidjson/filereadstream.h"
#include <cstdio>
using namespace rapidjson;
using namespace std;


size_t write_chunk(void* data, size_t size, size_t nmemb, void* user_data)
{
    string* buffer = static_cast<string*>(user_data);
    size_t total_size = size * nmemb;
    buffer->append(static_cast<char*>(data), total_size);
    return total_size;
}


void curlfunc(string& response,double lat, double lon)
{
    CURL* curl = curl_easy_init();
    if (curl == NULL)
    {
        cerr << "Failed to initialize CURL" << endl;
    }
    //tell curl which url to take
    string url = "https://api.open-meteo.com/v1/forecast?latitude="+ to_string(lat) + "&longitude=" + to_string(lon)+ "&daily=temperature_2m_max,temperature_2m_min";

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    //tell curl which function to call when it recieves data
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_chunk);

    /*
    give curl an address of a string to append the data to it
    ,saved in user_data pointer in write_chunk function
    */
    curl_easy_setopt(curl,CURLOPT_WRITEDATA,&response);

    CURLcode result = curl_easy_perform(curl);
    if (result != CURLE_OK)
    {
        cerr << "Error: " << curl_easy_strerror(result) << endl;
    }
    curl_easy_cleanup(curl);
}

void Widget::updateChart(double lat, double lon)
{

    //string variable to store the curl data
    string response;

    //varuable so we can parse with
    Document doc;

    //A series to make the graph
    QLineSeries *series1 = new QLineSeries();
    QLineSeries *series2 = new QLineSeries();


    //A  pointer to name the X axis with different names
    //instead of 0,1,2.... link the date to the number so
    //"2025-10-17"  is written insteadd of 0 and so on
    QCategoryAxis *axisX = new QCategoryAxis();


    curlfunc(response,lat,lon);


    /*
      *begin parsing
    */
    doc.Parse(response.c_str());

    //check for failure in parsing
    if(doc.HasParseError())
    {
        cout<<"error parsint the data"<<endl;
    }

    /*
        the parsing consist of different elements called members each member can be
            1-object like a folder may contain a member or another object
            2-just a member like a string on it's own
        so if we only want to find a member on it's own we just ask is there a member called ...
        ,but here we don't have a member on it's own we have members that contain other members,
        we calll the an object so in this example "daily" is a member and it is also an object
        containing other members like "time", "temperature_2m_max","temperature_2m_min" so
        we have to check for both is it a member and is it an object to avoid any misunderstanding
    */
    if(doc.HasMember("daily") && doc["daily"].IsObject())
    {
        const Value &daily = doc["daily"];
        int j=0;
        for(SizeType i=0;i<daily["time"].Size();i++)
        {

            axisX->append(daily["time"][i].GetString(),j);
            j++;
        }
    }

    if(doc.HasMember("daily") && doc["daily"].IsObject())
    {
        const Value &daily = doc["daily"];
        int j=0;
        for(SizeType i=0;i<daily["temperature_2m_max"].Size();i++)
        {

            series1->append(j,daily["temperature_2m_max"][i].GetDouble());
            j++;
        }

    }

    if(doc.HasMember("daily") && doc["daily"].IsObject())
    {
        const Value &daily = doc["daily"];
        int j=0;
        for(SizeType i=0;i<daily["temperature_2m_min"].Size();i++)
        {

            series2->append(j,daily["temperature_2m_min"][i].GetDouble());
            j++;
        }
    }

    /*
     * beginning of chart drawing
    */

    chart->removeAllSeries();
    chart->removeAxis(chart->axisX());

    chart->addSeries(series1);
    chart->addSeries(series2);

    chart->createDefaultAxes();

    chart->legend()->setVisible(true);
    chart->legend()->setAlignment(Qt::AlignTop);

    chart->setAxisX(axisX,series1);
    chart->setAxisX(axisX,series2);

    chart->axisY()->setTitleText("Temperature (°C)");
    axisX->setTitleText("Date");

    series1->setName("Max Temperature");
    series2->setName("Min Temperature");

    ui->chartview->setChart(chart);

}


Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    //A pointer to create a chart
    chart = new QChart();

    ui->setupUi(this);
    curl_global_init(CURL_GLOBAL_DEFAULT);

    //Adding items to the ComboBox
    ui->gov_box->addItem("Cairo");
    ui->gov_box->addItem("Alex");
    ui->gov_box->addItem("Ottawa");
    ui->gov_box->addItem("London");

    govCoords = {
        {"Cairo", QPointF(30.0444, 31.2357)},
        {"Alex", QPointF(31.2001, 29.9187)},
        {"Ottawa", QPointF(45.4215, -75.6992)},
        {"London", QPointF(51.5074, -0.1278)}
    };


}



Widget::~Widget()
{
    delete ui;
    curl_global_cleanup();
}

void Widget::on_gov_box_currentTextChanged(const QString &governorate)
{
    QPointF coord = govCoords[governorate];

    updateChart(coord.x(), coord.y());

}

