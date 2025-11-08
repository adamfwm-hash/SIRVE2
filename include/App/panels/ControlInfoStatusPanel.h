#pragma once
#include <QWidget>
class QLabel; class QPushButton; class QProgressBar; class QLineEdit; class QCheckBox;

class ControlInfoStatusPanel : public QWidget {
    Q_OBJECT
public:
    explicit ControlInfoStatusPanel(QWidget* parent = nullptr);
    void setOSMStatus(const QString& text);
    void setABPStatus(const QString& text);
    void setBusy(bool on);
    int  startFrame() const;  // -1 if empty
    int  stopFrame() const;   // -1 if empty
    bool interactiveSelection() const;
signals:
    void loadFramesRequested();
    void startStopEdited(int start, int stop);
private:
    QLabel* osmLabel_{}; QLabel* abpLabel_{}; QProgressBar* busy_{};
    QPushButton* btnLoadFrames_{}; QLineEdit* startEdit_{}; QLineEdit* stopEdit_{}; QCheckBox* interactive_{};
};