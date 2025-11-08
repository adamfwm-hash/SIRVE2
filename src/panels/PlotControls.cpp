#include "App/panels/PlotControls.h"
#include <QHBoxLayout>
#include <QCheckBox>
#include <QComboBox>
#include <QPushButton>
#include <QLabel>

PlotControls::PlotControls(QWidget* parent) : QWidget(parent) {
    auto* row = new QHBoxLayout(this);
    vis_ = new QCheckBox("Visible"); vis_->setChecked(true);
    legend_ = new QCheckBox("Legend");
    legendPos_ = new QComboBox; legendPos_->addItems({ "Inside Top-Right","Inside Top-Left","Inside Bottom-Right","Inside Bottom-Left","Outside Right","Outside Bottom" });
    sync_ = new QCheckBox("Sync"); sync_->setChecked(true);
    symbol_ = new QComboBox; symbol_->addItems({ "Circle","Square","Triangle","Cross" });
    addSeries_ = new QPushButton("Add Series");

    row->addWidget(new QLabel("Plot:")); row->addWidget(vis_); row->addWidget(legend_);
    row->addWidget(new QLabel("Legend Pos:")); row->addWidget(legendPos_);
    row->addWidget(sync_); row->addWidget(new QLabel("Symbol:")); row->addWidget(symbol_);
    row->addStretch(); row->addWidget(addSeries_); setLayout(row);

    connect(vis_, &QCheckBox::toggled, this, &PlotControls::visibilityToggled);
    connect(legend_, &QCheckBox::toggled, this, &PlotControls::legendToggled);
    connect(legendPos_, &QComboBox::currentIndexChanged, this, &PlotControls::legendPositionChanged);
    connect(sync_, &QCheckBox::toggled, this, &PlotControls::syncToggled);
    connect(symbol_, &QComboBox::currentIndexChanged, this, &PlotControls::symbolChanged);
    connect(addSeries_, &QPushButton::clicked, this, &PlotControls::addSeriesRequested);
}