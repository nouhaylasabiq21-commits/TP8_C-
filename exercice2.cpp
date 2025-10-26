#include <iostream>
#include <vector>
#include <memory>
#include <cmath>

struct Vec3 {
    float x, y, z;
};

float distance(const Vec3& a, const Vec3& b) {
    return std::sqrt(
        (a.x - b.x)*(a.x - b.x) +(a.y - b.y)*(a.y - b.y) +(a.z - b.z)*(a.z - b.z)
    );
}
class Lumiere {
public:
    virtual float intensite(const Vec3& position) = 0;
    virtual ~Lumiere() {}
};
class LumiereDirectionnelle : public Lumiere {
    Vec3 direction;
    float couleur;
public:
    LumiereDirectionnelle(const Vec3& dir, float col)
        : direction(dir), couleur(col) {}

    float intensite(const Vec3&) override {
        return couleur;
    }
};
class LumierePonctuelle : public Lumiere {
    Vec3 pos;
    float attenuation;
public:
    LumierePonctuelle(const Vec3& p, float att)
        : pos(p), attenuation(att) {}

    float intensite(const Vec3& point) override {
        float d = distance(point, pos);
        return attenuation / (1.0f + d);
    }
};
class LumiereSpot : public Lumiere {
    Vec3 pos;
    Vec3 dir;
    float angle;
public:
    LumiereSpot(const Vec3& p, const Vec3& d, float a)
        : pos(p), dir(d), angle(a) {}

    float intensite(const Vec3& point) override {
        float d = distance(point, pos);
        float intens = 1.0f / (1.0f + d);
        if (d > angle) intens = 0;

        return intens;
    }
};
float calculerEclairage(const Vec3& point,
                        const std::vector<std::unique_ptr<Lumiere>>& lumieres)
{
    float total = 0;
    for (const auto& l : lumieres)
        total += l->intensite(point);
    return total;
}
int main() {
    std::vector<std::unique_ptr<Lumiere>> lumieres;

    lumieres.push_back(std::make_unique<LumiereDirectionnelle>(Vec3{1,0,0}, 0.8f));
    lumieres.push_back(std::make_unique<LumierePonctuelle>(Vec3{0,0,0}, 5.0f));
    lumieres.push_back(std::make_unique<LumiereSpot>(Vec3{2,2,2}, Vec3{0,-1,0}, 3.0f));

    Vec3 testPoints[] = {
        {8, 6, 1},
        {9, 3, 9},
        {3, 5, 2}
    };

    for (const auto& p : testPoints) {
        std::cout << "Eclairage au point ("
                  << p.x << "," << p.y << "," << p.z << ") : "
                  << calculerEclairage(p, lumieres) << "\n";
    }

    return 0;
}
