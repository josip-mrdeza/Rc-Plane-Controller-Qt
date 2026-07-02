#ifndef PLANE_PACKET_H
#define PLANE_PACKET_H

class plane_packet_physical
{
public:
    plane_packet_physical();
    float
    accelx=0,accely=0,accelz=1,
    speedx=0.27f,speedy=0.12f,speedz=0,
    gyrox=60,gyroy=0,gyroz=0,
    temperature=23,
    altitude=1.05f,
    pressure=1.03f;
};

class plane_packet_electrical
{
public:
    plane_packet_electrical();
    float
    vbat = 3.7f*4,batcurrent = 1.0f,
    vsolar = 11.9f,solarcurrent = 1.563f;
};

class plane_packet
{
public:
    plane_packet();
    plane_packet_physical part1;
    plane_packet_electrical part2;
};

#endif // PLANE_PACKET_H
