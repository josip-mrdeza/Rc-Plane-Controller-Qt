#ifndef LOCATION_DIALOG_H
#define LOCATION_DIALOG_H

#include <QDialog>

namespace Ui {
class location_dialog;
}

class LocationDialog : public QDialog
{
    Q_OBJECT

public:
    explicit LocationDialog(QWidget *parent = nullptr);
    ~LocationDialog();

    double latitude() const;
    double longitude() const;
    double altitude() const;
    int zoomLevel() const;
    bool isSimulationEnabled() const;

    void setCoordinates(double lat, double lon, double alt = 150.0, int zoom = 13);

private slots:
    void onPresetChanged(int index);
    void onAcceptClicked();

private:
    Ui::location_dialog *ui;
    void loadSettings();
    void saveSettings();
};

#endif // LOCATION_DIALOG_H
