// Chart visualizer implementation
#include "visualization/chartvisualizer.h"
#include <QPainter>
#include <QtCharts/QChart>
#include <QtCharts/QChartView>
#include <QtCharts/QLineSeries>
#include <QtCharts/QValueAxis>

ChartVisualizer::ChartVisualizer(QObject *parent)
    : IDataSink(parent), m_chart(new QChart()),
      m_chartView(new QChartView(m_chart)), m_series(new QLineSeries()),
      m_axisX(new QValueAxis()), m_axisY(new QValueAxis()) {
  m_chart->addSeries(m_series);
  m_chart->addAxis(m_axisX, Qt::AlignBottom);
  m_chart->addAxis(m_axisY, Qt::AlignLeft);
  m_series->attachAxis(m_axisX);
  m_series->attachAxis(m_axisY);
  m_axisX->setRange(0, 60);
  m_axisY->setRange(0, 100);
  m_chartView->setRenderHint(QPainter::Antialiasing);
}

QChartView *ChartVisualizer::view() const { return m_chartView; }

void ChartVisualizer::onData(const QVariantMap &data) {
  bool ok = false;
  double v = data.value("field0").toDouble(&ok);
  if (!ok)
    return;
  m_series->append(m_index++, v);
  if (m_index > 60) {
    m_axisX->setRange(m_index - 60, m_index);
  }
}

extern "C" IDataSink *createChartVisualizer(QObject *parent) {
  return new ChartVisualizer(parent);
}
