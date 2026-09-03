#ifndef PID_CONFIG_WIDGET_H
#define PID_CONFIG_WIDGET_H

#include <QFrame>
#include <QMap>
#include <QVector>
#include "pid_graph_widget.h"

namespace Ui {
class pid_config_widget;
}

struct ActuatorPidConfig {
    QString id;
    QString name;
    QString category;
    QString description;
    QString role;
    int minPwm = 1000;
    int maxPwm = 2000;
    int neutralPwm = 1500;

    double kp = 1.0;
    double ki = 0.3;
    double kd = 0.05;
    double ff = 0.0;
    double imax = 50.0;
    double dFilterHz = 40.0;

    QVector<PidPoint> pPoints;
    QVector<PidPoint> iPoints;
    QVector<PidPoint> dPoints;
};

class pid_config_widget : public QFrame
{
    Q_OBJECT

public:
    explicit pid_config_widget(QWidget *parent = nullptr);
    ~pid_config_widget();

    const ActuatorPidConfig* currentConfig() const;

signals:
    void uploadPidRequested(const QString &actuatorId, double kp, double ki, double kd, double ff);
    void fetchPidRequested(const QString &actuatorId);
    void statusMessageLogged(const QString &message);

private slots:
    void onActuatorSelected(int index);
    void onGainSpinboxChanged();
    void onPointSelected(PidCurveType type, int index, double x, double y);
    void onGraphPointsChanged(PidCurveType type);
    void onPointEditorChanged();
    void onPresetApplied(int presetIndex);
    void onCurvePillClicked();
    void onUploadClicked();
    void onFetchClicked();
    void onResetClicked();
    void onSaveProfileClicked();
    void onLoadProfileClicked();

private:
    Ui::pid_config_widget *ui;

    void initializeActuatorDatabase();
    void loadActuatorToUi(const QString &actuatorId);
    void saveCurrentUiToActuator();
    void updateAirframeSchematic(const ActuatorPidConfig &cfg);

    QMap<QString, ActuatorPidConfig> m_actuators;
    QStringList m_actuatorIds;
    QString m_currentActuatorId;
    bool m_updatingUi = false;
};

#endif // PID_CONFIG_WIDGET_H
