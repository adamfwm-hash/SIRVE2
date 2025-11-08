#pragma once
#include <QWidget>
class QCheckBox; class QComboBox; class QPushButton;
class PlotControls : public QWidget {
    Q_OBJECT
public: explicit PlotControls(QWidget* parent = nullptr);
signals:
    void visibilityToggled(bool on); void legendToggled(bool on);
    void legendPositionChanged(int idx); void symbolChanged(int idx);
    void syncToggled(bool on); void addSeriesRequested();
private:
    QCheckBox* vis_{}, * legend_{}, * sync_{}; QComboBox* symbol_{}, * legendPos_{}; QPushButton* addSeries_{};
};