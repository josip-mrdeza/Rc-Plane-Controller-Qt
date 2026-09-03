#ifndef PLANE_PACKET_H
#define PLANE_PACKET_H

#include <QString>
#include <QVector>

class plane_packet_physical
{
public:
    plane_packet_physical();
    float
    accelx=0,accely=0,accelz=0,
    speedx=0,speedy=0,speedz=0,
    gyrox=0,gyroy=0,gyroz=0,
    temperature=0,
    altitude=0,
    pressure=0;
};

class plane_packet_electrical
{
public:
    plane_packet_electrical();
    float
    vbat = 3.7f*4,batcurrent = 1.0f,
    vsolar = 11.9f,solarcurrent = 1.563f;
    float net_current = -1.0f; // + for charging, - for discharging
    QVector<float> cell_voltages;
    bool has_cell_voltages = false;
};

class plane_packet
{
public:
    plane_packet();
    plane_packet_physical part1;
    plane_packet_electrical part2;

    QString plane_name = "UNKNOWN";
    bool has_name = false;
    double lat = 0.0;
    double lon = 0.0;
    double alt = 0.0;
    double heading = 0.0;
    double speed = 0.0;
    bool has_gps = false;
    float rssi = -65.0f;
    float snr = 10.0f;
    bool has_radio_metrics = false;
};

class controller_packet
{
public:
    controller_packet();
    QString controller_name = "CONTROLLER";
    double lat = 45.8150;
    double lon = 15.9819;
    double alt = 135.0;
    bool has_gps = false;
    float rssi = -65.0f;
    float snr = 10.0f;
    bool has_radio_metrics = false;
};

#endif // PLANE_PACKET_H
