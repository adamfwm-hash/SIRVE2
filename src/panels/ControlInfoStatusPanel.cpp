#include "App/panels/ControlInfoStatusPanel.h"
#include <QHBoxLayout>
#include <QPushButton>
#include <QProgressBar>
#include <QCheckBox>
#include <QLineEdit>
#include <QLabel>

ControlInfoStatusPanel::ControlInfoStatusPanel(QWidget* parent) : QWidget(parent) {
    auto* row = new QHBoxLayout(this);
    osmLabel_ = new QLabel("OSM: not loaded");
    abpLabel_ = new QLabel("ABP: not loaded");

    startEdit_ = new QLineEdit; startEdit_->setPlaceholderText("Start Frame"); startEdit_->setFixedWidth(90);
    stopEdit_ = new QLineEdit; stopEdit_->setPlaceholderText("Stop Frame");  stopEdit_->setFixedWidth(90);
    interactive_ = new QCheckBox("Interactive plot selection");

    btnLoadFrames_ = new QPushButton("Load Frames");

    busy_ = new QProgressBar; busy_->setRange(0, 0); busy_->setVisible(false); busy_->setFixedWidth(120);

    row->addWidget(osmLabel_);
    row->addSpacing(12);
    row->addWidget(abpLabel_);
    row->addSpacing(12);
    row->addWidget(new QLabel("Range:"));
    row->addWidget(startEdit_);
    row->addWidget(stopEdit_);
    row->addWidget(interactive_);
    row->addSpacing(12);
    row->addWidget(btnLoadFrames_);
    row->addStretch();
    row->addWidget(busy_);
    setLayout(row);

    auto emitEdited = [this] {
        bool ok1 = false, ok2 = false; int s = startEdit_->text().toInt(&ok1); int e = stopEdit_->text().toInt(&ok2);
        if (ok1 && ok2 && e >= s) emit startStopEdited(s, e);
    };
    connect(startEdit_, &QLineEdit::editingFinished, this, emitEdited);
    connect(stopEdit_, &QLineEdit::editingFinished, this, emitEdited);
    connect(btnLoadFrames_, &QPushButton::clicked, this, &ControlInfoStatusPanel::loadFramesRequested);
}

void ControlInfoStatusPanel::setOSMStatus(const QString& t) { osmLabel_->setText(t); }
void ControlInfoStatusPanel::setABPStatus(const QString& t) { abpLabel_->setText(t); }
void ControlInfoStatusPanel::setBusy(bool on) { busy_->setVisible(on); }
int  ControlInfoStatusPanel::startFrame() const { bool ok = false; int v = startEdit_->text().toInt(&ok); return ok ? v : -1; }
int  ControlInfoStatusPanel::stopFrame()  const { bool ok = false; int v = stopEdit_->text().toInt(&ok);  return ok ? v : -1; }
bool ControlInfoStatusPanel::interactiveSelection() const { return interactive_->isChecked(); }