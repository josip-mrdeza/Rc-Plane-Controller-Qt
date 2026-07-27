#ifndef PLANE_PACKET_H
#define PLANE_PACKET_H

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
};

class plane_packet
{
public:
    plane_packet();
    plane_packet_physical part1;
    plane_packet_electrical part2;
};

#endif // PLANE_PACKET_H
