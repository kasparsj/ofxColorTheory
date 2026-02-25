#include "ColorUtil.h"

#include <cmath>

namespace ofxColorTheory {
namespace {

constexpr double kPi = 3.14159265358979323846;

inline double degToRad(double deg) {
    return deg * (kPi / 180.0);
}

}  // namespace

const std::array<std::array<int, 2>, kRybWheelSize> ColorUtil::RYB_WHEEL = {
    {{0, 0},   {15, 8},   {30, 17},  {45, 26},  {60, 34},  {75, 41},  {90, 48},  {105, 54}, {120, 60},
     {135, 81}, {150, 103}, {165, 123}, {180, 138}, {195, 155}, {210, 171}, {225, 187}, {240, 204},
     {255, 219}, {270, 234}, {285, 251}, {300, 267}, {315, 282}, {330, 298}, {345, 329}, {360, 0}}};

float ColorUtil::diffLab(const Vector3f& lab1, const Vector3f& lab2) {
    const double kL = 1.0;
    const double kC = 1.0;
    const double kH = 1.0;
    const double deg360InRad = degToRad(360.0);
    const double deg180InRad = degToRad(180.0);
    const double pow25To7 = 6103515625.0;  // 25^7

    const double c1 = std::sqrt((lab1.y * lab1.y) + (lab1.z * lab1.z));
    const double c2 = std::sqrt((lab2.y * lab2.y) + (lab2.z * lab2.z));
    const double barC = (c1 + c2) / 2.0;
    const double g = 0.5 * (1.0 - std::sqrt(std::pow(barC, 7.0) / (std::pow(barC, 7.0) + pow25To7)));

    const double a1Prime = (1.0 + g) * lab1.y;
    const double a2Prime = (1.0 + g) * lab2.y;
    const double cPrime1 = std::sqrt((a1Prime * a1Prime) + (lab1.z * lab1.z));
    const double cPrime2 = std::sqrt((a2Prime * a2Prime) + (lab2.z * lab2.z));

    double hPrime1;
    if (lab1.z == 0.0f && a1Prime == 0.0) {
        hPrime1 = 0.0;
    } else {
        hPrime1 = std::atan2(lab1.z, a1Prime);
        if (hPrime1 < 0.0) {
            hPrime1 += deg360InRad;
        }
    }

    double hPrime2;
    if (lab2.z == 0.0f && a2Prime == 0.0) {
        hPrime2 = 0.0;
    } else {
        hPrime2 = std::atan2(lab2.z, a2Prime);
        if (hPrime2 < 0.0) {
            hPrime2 += deg360InRad;
        }
    }

    const double deltaLPrime = lab2.x - lab1.x;
    const double deltaCPrime = cPrime2 - cPrime1;

    double deltaHPrime;
    const double cPrimeProduct = cPrime1 * cPrime2;
    if (cPrimeProduct == 0.0) {
        deltaHPrime = 0.0;
    } else {
        double deltaHPrimeRaw = hPrime2 - hPrime1;
        if (deltaHPrimeRaw < -deg180InRad) {
            deltaHPrimeRaw += deg360InRad;
        } else if (deltaHPrimeRaw > deg180InRad) {
            deltaHPrimeRaw -= deg360InRad;
        }
        deltaHPrime = 2.0 * std::sqrt(cPrimeProduct) * std::sin(deltaHPrimeRaw / 2.0);
    }

    const double barLPrime = (lab1.x + lab2.x) / 2.0;
    const double barCPrime = (cPrime1 + cPrime2) / 2.0;

    const double hPrimeSum = hPrime1 + hPrime2;
    double barHPrime;
    if (cPrimeProduct == 0.0) {
        barHPrime = hPrimeSum;
    } else if (std::abs(hPrime1 - hPrime2) <= deg180InRad) {
        barHPrime = hPrimeSum / 2.0;
    } else if (hPrimeSum < deg360InRad) {
        barHPrime = (hPrimeSum + deg360InRad) / 2.0;
    } else {
        barHPrime = (hPrimeSum - deg360InRad) / 2.0;
    }

    const double t = 1.0 - (0.17 * std::cos(barHPrime - degToRad(30.0))) +
                     (0.24 * std::cos(2.0 * barHPrime)) +
                     (0.32 * std::cos((3.0 * barHPrime) + degToRad(6.0))) -
                     (0.20 * std::cos((4.0 * barHPrime) - degToRad(63.0)));

    const double deltaTheta = degToRad(30.0) *
                              std::exp(-std::pow((barHPrime - degToRad(275.0)) / degToRad(25.0), 2.0));
    const double rC = 2.0 * std::sqrt(std::pow(barCPrime, 7.0) / (std::pow(barCPrime, 7.0) + pow25To7));
    const double sL = 1.0 + ((0.015 * std::pow(barLPrime - 50.0, 2.0)) /
                             std::sqrt(20.0 + std::pow(barLPrime - 50.0, 2.0)));
    const double sC = 1.0 + (0.045 * barCPrime);
    const double sH = 1.0 + (0.015 * barCPrime * t);
    const double rT = -std::sin(2.0 * deltaTheta) * rC;

    const double deltaE = std::sqrt(
        std::pow(deltaLPrime / (kL * sL), 2.0) + std::pow(deltaCPrime / (kC * sC), 2.0) +
        std::pow(deltaHPrime / (kH * sH), 2.0) +
        (rT * (deltaCPrime / (kC * sC)) * (deltaHPrime / (kH * sH))));

    return static_cast<float>(deltaE);
}

Vector3f ColorUtil::XYZToRGB(const Vector3f& xyz) {
    float r = 0.0f;
    float g = 0.0f;
    float b = 0.0f;
    xyzToRgb(xyz, r, g, b);
    return Vector3f(r, g, b);
}

Vector3f ColorUtil::XYZToLab(const Vector3f& xyz) {
    float x = xyz.x / wX;
    float y = xyz.y / wY;
    float z = xyz.z / wZ;

    x = (x > 0.008856f) ? std::cbrt(x) : ((7.787f * x) + (16.0f / 116.0f));
    y = (y > 0.008856f) ? std::cbrt(y) : ((7.787f * y) + (16.0f / 116.0f));
    z = (z > 0.008856f) ? std::cbrt(z) : ((7.787f * z) + (16.0f / 116.0f));

    return Vector3f((116.0f * y) - 16.0f, 500.0f * (x - y), 200.0f * (y - z));
}

Vector3f ColorUtil::XYZToLch(const Vector3f& xyz) {
    const Vector3f lab = XYZToLab(xyz);
    const float c = std::sqrt(lab.y * lab.y + lab.z * lab.z);
    float h = static_cast<float>(std::atan2(lab.z, lab.y) * (180.0 / kPi));
    if (h < 0.0f) {
        h += 360.0f;
    }
    return Vector3f(lab.x, c, h);
}

float ColorUtil::labInv(float x) {
    const float pow3 = std::pow(x, 3.0f);
    if (pow3 > 0.008856f) {
        return pow3;
    }
    return (x - (16.0f / 116.0f)) / 7.787f;
}

Vector3f ColorUtil::LabToXYZ(const Vector3f& lab) {
    const float l = (lab.x + 16.0f) / 116.0f;
    const float a = l + (lab.y / 500.0f);
    const float b = l - (lab.z / 200.0f);

    return Vector3f(wX * labInv(a), wY * labInv(l), wZ * labInv(b));
}

Vector3f ColorUtil::LabToLch(const Vector3f& lab) {
    const float c = std::sqrt(lab.y * lab.y + lab.z * lab.z);
    float h = static_cast<float>(std::atan2(lab.z, lab.y) * (180.0 / kPi));
    if (h < 0.0f) {
        h += 360.0f;
    }
    return Vector3f(lab.x, c, h);
}

Vector3f ColorUtil::LchToLab(const Vector3f& lch) {
    const float degToRad = static_cast<float>(kPi / 180.0);
    const float a = std::cos(degToRad * lch.z) * lch.y;
    const float b = std::sin(degToRad * lch.z) * lch.y;
    return Vector3f(lch.x, a, b);
}

Vector3f ColorUtil::LchToXYZ(const Vector3f& lch) {
    return LabToXYZ(LchToLab(lch));
}

}  // namespace ofxColorTheory
