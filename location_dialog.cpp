#include "location_dialog.h"
#include "ui_location_dialog.h"
#include <QSettings>

struct PresetLocation {
    const char* name;
    double lat;
    double lon;
    double alt;
    int zoom;
};

static const PresetLocation PRESETS[] = {
    {"Custom Coordinates", 0.0, 0.0, 150.0, 14},
    {"Zagreb Air Base (HQ)", 45.8150, 15.9819, 135.0, 14},
    {"Edwards Air Force Base (USA)", 34.9055, -117.8837, 701.0, 14},
    {"Nellis AFB / Groom Lake (USA)", 36.2411, -115.0505, 570.0, 13},
    {"London Tactical Sector (UK)", 51.5074, -0.1278, 25.0, 13},
    {"Tokyo Bay Airspace (JP)", 35.6762, 139.6503, 40.0, 13},
    {"Frankfurt Main Hub (DE)", 50.0379, 8.5622, 111.0, 14}
};

LocationDialog::LocationDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::location_dialog)
{
    ui->setupUi(this);

    for (const auto &preset : PRESETS) {
        ui->presetComboBox->addItem(preset.name);
    }

    connect(ui->presetComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &LocationDialog::onPresetChanged);
    connect(ui->acceptButton, &QPushButton::clicked, this, &LocationDialog::onAcceptClicked);
    connect(ui->cancelButton, &QPushButton::clicked, this, &QDialog::reject);

    loadSettings();
}

LocationDialog::~LocationDialog()
{
    delete ui;
}

double LocationDialog::latitude() const
{
    return ui->latSpinBox->value();
}

double LocationDialog::longitude() const
{
    return ui->lonSpinBox->value();
}

double LocationDialog::altitude() const
{
    return ui->altSpinBox->value();
}

int LocationDialog::zoomLevel() const
{
    return ui->zoomSpinBox->value();
}

bool LocationDialog::isSimulationEnabled() const
{
    return ui->simCheckBox->isChecked();
}

void LocationDialog::setCoordinates(double lat, double lon, double alt, int zoom)
{
    ui->latSpinBox->setValue(lat);
    ui->lonSpinBox->setValue(lon);
    ui->altSpinBox->setValue(alt);
    ui->zoomSpinBox->setValue(zoom);
}

void LocationDialog::onPresetChanged(int index)
{
    if (index > 0 && index < static_cast<int>(sizeof(PRESETS) / sizeof(PRESETS[0]))) {
        const auto &p = PRESETS[index];
        ui->latSpinBox->setValue(p.lat);
        ui->lonSpinBox->setValue(p.lon);
        ui->altSpinBox->setValue(p.alt);
        ui->zoomSpinBox->setValue(p.zoom);
    }
}

void LocationDialog::onAcceptClicked()
{
    saveSettings();
    accept();
}

void LocationDialog::loadSettings()
{
    QSettings settings("PlaneController", "TacticalGCS");
    double lat = settings.value("coords/lat", 45.8150).toDouble();
    double lon = settings.value("coords/lon", 15.9819).toDouble();
    double alt = settings.value("coords/alt", 150.0).toDouble();
    int zoom = settings.value("coords/zoom", 14).toInt();
    bool sim = settings.value("coords/sim", true).toBool();

    ui->latSpinBox->setValue(lat);
    ui->lonSpinBox->setValue(lon);
    ui->altSpinBox->setValue(alt);
    ui->zoomSpinBox->setValue(zoom);
    ui->simCheckBox->setChecked(sim);
}

void LocationDialog::saveSettings()
{
    QSettings settings("PlaneController", "TacticalGCS");
    settings.setValue("coords/lat", ui->latSpinBox->value());
    settings.setValue("coords/lon", ui->lonSpinBox->value());
    settings.setValue("coords/alt", ui->altSpinBox->value());
    settings.setValue("coords/zoom", ui->zoomSpinBox->value());
    settings.setValue("coords/sim", ui->simCheckBox->isChecked());
}
