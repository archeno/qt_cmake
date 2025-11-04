#pragma once
#include "visualization/idatasink.h"
#include <QVariantMap>
#include <QtCharts/QChartView>
#include <QtCharts/QLineSeries>
#include <QtCharts/QValueAxis>

class ChartVisualizer : public IDataSink {
  Q_OBJECT
public:
  explicit ChartVisualizer(QObject *parent = nullptr);
  QChartView *view() const; // Access the chart view widget
public slots:
  void onData(const QVariantMap &data) override;

private:
  QChart *m_chart{nullptr};
  QChartView *m_chartView{nullptr};
  QLineSeries *m_series{nullptr};
  QValueAxis *m_axisX{nullptr};
  QValueAxis *m_axisY{nullptr};
  int m_index{0};
};

extern "C" IDataSink *createChartVisualizer(QObject *parent = nullptr);
