/********************************************************************************
** Form generated from reading UI file 'location_dialog.ui'
**
** Created by: Qt User Interface Compiler version 6.10.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_LOCATION_DIALOG_H
#define UI_LOCATION_DIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_location_dialog
{
public:
    QVBoxLayout *verticalLayout;
    QLabel *headerLabel;
    QGroupBox *presetGroup;
    QHBoxLayout *horizontalLayout_preset;
    QComboBox *presetComboBox;
    QGroupBox *coordsGroup;
    QGridLayout *gridLayout_coords;
    QLabel *latLabel;
    QDoubleSpinBox *latSpinBox;
    QLabel *lonLabel;
    QDoubleSpinBox *lonSpinBox;
    QLabel *altLabel;
    QDoubleSpinBox *altSpinBox;
    QLabel *zoomLabel;
    QSpinBox *zoomSpinBox;
    QCheckBox *simCheckBox;
    QSpacerItem *verticalSpacer;
    QHBoxLayout *buttonLayout;
    QPushButton *cancelButton;
    QPushButton *acceptButton;

    void setupUi(QDialog *location_dialog)
    {
        if (location_dialog->objectName().isEmpty())
            location_dialog->setObjectName("location_dialog");
        location_dialog->resize(460, 400);
        location_dialog->setStyleSheet(QString::fromUtf8("QDialog {\n"
"    background-color: #171a1e;\n"
"    color: #e0e6ed;\n"
"    border: 2px solid #2e3846;\n"
"}\n"
"QLabel {\n"
"    color: #9cb0c7;\n"
"    font-family: 'Consolas', 'Segoe UI', monospace;\n"
"    font-size: 11px;\n"
"}\n"
"QGroupBox {\n"
"    color: #00e676;\n"
"    border: 1px solid #2e3846;\n"
"    border-radius: 4px;\n"
"    margin-top: 18px;\n"
"    font-weight: bold;\n"
"    font-family: 'Consolas', monospace;\n"
"    font-size: 11px;\n"
"}\n"
"QGroupBox::title {\n"
"    subcontrol-origin: margin;\n"
"    subcontrol-position: top left;\n"
"    padding: 0 5px;\n"
"    background-color: #171a1e;\n"
"}\n"
"QComboBox, QDoubleSpinBox, QSpinBox {\n"
"    background-color: #0e1114;\n"
"    border: 1px solid #333d4b;\n"
"    border-radius: 3px;\n"
"    color: #00ffaa;\n"
"    padding: 5px;\n"
"    font-family: 'Consolas', monospace;\n"
"    font-size: 12px;\n"
"    font-weight: bold;\n"
"}\n"
"QComboBox:focus, QDoubleSpinBox:focus, QSpinBox:focus {\n"
"    border: 1px solid #00e676;\n"
"}\n"
"QPush"
                        "Button#acceptButton {\n"
"    background-color: #1b382b;\n"
"    color: #00ff88;\n"
"    border: 1px solid #00e676;\n"
"    border-radius: 4px;\n"
"    padding: 8px;\n"
"    font-family: 'Consolas', monospace;\n"
"    font-size: 12px;\n"
"    font-weight: bold;\n"
"}\n"
"QPushButton#acceptButton:hover {\n"
"    background-color: #24523b;\n"
"    color: #ffffff;\n"
"}\n"
"QPushButton#cancelButton {\n"
"    background-color: #20262e;\n"
"    color: #9cb0c7;\n"
"    border: 1px solid #3a4554;\n"
"    border-radius: 4px;\n"
"    padding: 8px;\n"
"    font-family: 'Consolas', monospace;\n"
"    font-size: 12px;\n"
"}\n"
"QPushButton#cancelButton:hover {\n"
"    background-color: #2d3642;\n"
"    color: #ffffff;\n"
"}\n"
"QCheckBox {\n"
"    color: #00b0ff;\n"
"    font-family: 'Consolas', monospace;\n"
"    font-size: 11px;\n"
"    font-weight: bold;\n"
"}\n"
"QCheckBox::indicator:checked {\n"
"    background-color: #00e676;\n"
"    border: 1px solid #00ffaa;\n"
"}\n"
"QCheckBox::indicator:unchecked {\n"
"    backg"
                        "round-color: #0e1114;\n"
"    border: 1px solid #333d4b;\n"
"}"));
        verticalLayout = new QVBoxLayout(location_dialog);
        verticalLayout->setSpacing(12);
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout->setContentsMargins(16, 16, 16, 16);
        headerLabel = new QLabel(location_dialog);
        headerLabel->setObjectName("headerLabel");
        headerLabel->setStyleSheet(QString::fromUtf8("color: #00e676; font-size: 13px; font-weight: bold; font-family: 'Consolas', monospace;"));
        headerLabel->setAlignment(Qt::AlignmentFlag::AlignCenter);

        verticalLayout->addWidget(headerLabel);

        presetGroup = new QGroupBox(location_dialog);
        presetGroup->setObjectName("presetGroup");
        horizontalLayout_preset = new QHBoxLayout(presetGroup);
        horizontalLayout_preset->setObjectName("horizontalLayout_preset");
        presetComboBox = new QComboBox(presetGroup);
        presetComboBox->setObjectName("presetComboBox");
        presetComboBox->setMinimumSize(QSize(0, 32));

        horizontalLayout_preset->addWidget(presetComboBox);


        verticalLayout->addWidget(presetGroup);

        coordsGroup = new QGroupBox(location_dialog);
        coordsGroup->setObjectName("coordsGroup");
        gridLayout_coords = new QGridLayout(coordsGroup);
        gridLayout_coords->setObjectName("gridLayout_coords");
        gridLayout_coords->setHorizontalSpacing(10);
        gridLayout_coords->setVerticalSpacing(10);
        latLabel = new QLabel(coordsGroup);
        latLabel->setObjectName("latLabel");

        gridLayout_coords->addWidget(latLabel, 0, 0, 1, 1);

        latSpinBox = new QDoubleSpinBox(coordsGroup);
        latSpinBox->setObjectName("latSpinBox");
        latSpinBox->setDecimals(6);
        latSpinBox->setMinimum(-85.000000000000000);
        latSpinBox->setMaximum(85.000000000000000);
        latSpinBox->setSingleStep(0.005000000000000);
        latSpinBox->setValue(45.814999999999998);

        gridLayout_coords->addWidget(latSpinBox, 0, 1, 1, 1);

        lonLabel = new QLabel(coordsGroup);
        lonLabel->setObjectName("lonLabel");

        gridLayout_coords->addWidget(lonLabel, 1, 0, 1, 1);

        lonSpinBox = new QDoubleSpinBox(coordsGroup);
        lonSpinBox->setObjectName("lonSpinBox");
        lonSpinBox->setDecimals(6);
        lonSpinBox->setMinimum(-180.000000000000000);
        lonSpinBox->setMaximum(180.000000000000000);
        lonSpinBox->setSingleStep(0.005000000000000);
        lonSpinBox->setValue(15.981900000000000);

        gridLayout_coords->addWidget(lonSpinBox, 1, 1, 1, 1);

        altLabel = new QLabel(coordsGroup);
        altLabel->setObjectName("altLabel");

        gridLayout_coords->addWidget(altLabel, 2, 0, 1, 1);

        altSpinBox = new QDoubleSpinBox(coordsGroup);
        altSpinBox->setObjectName("altSpinBox");
        altSpinBox->setDecimals(1);
        altSpinBox->setMinimum(0.000000000000000);
        altSpinBox->setMaximum(25000.000000000000000);
        altSpinBox->setSingleStep(10.000000000000000);
        altSpinBox->setValue(150.000000000000000);

        gridLayout_coords->addWidget(altSpinBox, 2, 1, 1, 1);

        zoomLabel = new QLabel(coordsGroup);
        zoomLabel->setObjectName("zoomLabel");

        gridLayout_coords->addWidget(zoomLabel, 3, 0, 1, 1);

        zoomSpinBox = new QSpinBox(coordsGroup);
        zoomSpinBox->setObjectName("zoomSpinBox");
        zoomSpinBox->setMinimum(3);
        zoomSpinBox->setMaximum(18);
        zoomSpinBox->setValue(14);

        gridLayout_coords->addWidget(zoomSpinBox, 3, 1, 1, 1);


        verticalLayout->addWidget(coordsGroup);

        simCheckBox = new QCheckBox(location_dialog);
        simCheckBox->setObjectName("simCheckBox");
        simCheckBox->setChecked(true);

        verticalLayout->addWidget(simCheckBox);

        verticalSpacer = new QSpacerItem(20, 10, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout->addItem(verticalSpacer);

        buttonLayout = new QHBoxLayout();
        buttonLayout->setObjectName("buttonLayout");
        cancelButton = new QPushButton(location_dialog);
        cancelButton->setObjectName("cancelButton");

        buttonLayout->addWidget(cancelButton);

        acceptButton = new QPushButton(location_dialog);
        acceptButton->setObjectName("acceptButton");

        buttonLayout->addWidget(acceptButton);


        verticalLayout->addLayout(buttonLayout);


        retranslateUi(location_dialog);

        QMetaObject::connectSlotsByName(location_dialog);
    } // setupUi

    void retranslateUi(QDialog *location_dialog)
    {
        location_dialog->setWindowTitle(QCoreApplication::translate("location_dialog", "TACTICAL NAVIGATION SETUP", nullptr));
        headerLabel->setText(QCoreApplication::translate("location_dialog", "// INITIALIZE MISSION COORDINATES //", nullptr));
        presetGroup->setTitle(QCoreApplication::translate("location_dialog", " QUICK PRESETS ", nullptr));
        coordsGroup->setTitle(QCoreApplication::translate("location_dialog", " TACTICAL COORDINATES ", nullptr));
        latLabel->setText(QCoreApplication::translate("location_dialog", "LATITUDE (\302\260N/S):", nullptr));
        lonLabel->setText(QCoreApplication::translate("location_dialog", "LONGITUDE (\302\260E/W):", nullptr));
        altLabel->setText(QCoreApplication::translate("location_dialog", "ALTITUDE (m MSL):", nullptr));
        zoomLabel->setText(QCoreApplication::translate("location_dialog", "INITIAL ZOOM LEVEL:", nullptr));
        simCheckBox->setText(QCoreApplication::translate("location_dialog", "ENABLE DEMO FLIGHT TELEMETRY (SIMULATION)", nullptr));
        cancelButton->setText(QCoreApplication::translate("location_dialog", "CANCEL", nullptr));
        acceptButton->setText(QCoreApplication::translate("location_dialog", "ENGAGE COORDINATES", nullptr));
    } // retranslateUi

};

namespace Ui {
    class location_dialog: public Ui_location_dialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_LOCATION_DIALOG_H
