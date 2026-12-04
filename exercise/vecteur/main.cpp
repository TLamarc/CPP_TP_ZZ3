#include <cmath>
#include <cstdlib>
#include <forward_list>
#include <iostream>
#include <numbers>
#include <type_traits>
#include <vector>

#ifndef STEP
#define STEP 1
#endif

#include "vecteur.hpp"
#include "cartesien.hpp"
#include "direction.hpp"

#if STEP >= 4
#include "groupe.hpp"
#endif

void check(bool condition, const char* message) {
    if (!condition) {
        std::cerr << "ECHEC - " << message << '\n';
        std::exit(EXIT_FAILURE);
    }

    std::cout << "OK - " << message << '\n';
}

bool proche(double a, double b) {
    return std::abs(a - b) < 1e-8;
}

int main() {
    constexpr double pi = std::numbers::pi;

    // 1. Classes, héritage et conversions
    const Cartesien c(3.0, 4.0);
    check(proche(c.getX(), 3.0) && proche(c.getY(), 4.0),
          "1a - Coordonnees cartesiennes");

    const Vecteur& baseC = c;
    const Cartesien copie = baseC.versCartesien();
    check(proche(copie.getX(), 3.0) && proche(copie.getY(), 4.0),
          "1b - Conversion depuis Cartesien via Vecteur");

    const Direction d(2.0, pi / 2.0);
    const Vecteur& baseD = d;
    const Cartesien converti = baseD.versCartesien();
    check(proche(converti.getX(), 0.0) && proche(converti.getY(), 2.0),
          "1c - Conversion depuis Direction via Vecteur");

    const Direction depuisC(c);
    check(proche(depuisC.getNorme(), 5.0)
              && proche(depuisC.getAngle(), std::atan2(4.0, 3.0)),
          "1d - Conversion de Cartesien vers Direction");

#if STEP >= 2
    Direction angle(3.0, 3.0 * pi / 2.0);
    check(proche(angle.getAngle(), -pi / 2.0),
          "2a - Normalisation dans le constructeur");

    angle.setAngle(-3.0 * pi / 2.0);
    check(proche(angle.getAngle(), pi / 2.0)
              && proche(angle.getNorme(), 3.0),
          "2b - Normalisation avec setAngle");
#endif

#if STEP >= 3
    const Cartesien a(6.0, 4.0);

    const Cartesien somme = a + Cartesien(2.0, -1.0);
    check(proche(somme.getX(), 8.0) && proche(somme.getY(), 3.0),
          "3a - Addition");

    const Cartesien diff = a - Cartesien(2.0, -1.0);
    check(proche(diff.getX(), 4.0) && proche(diff.getY(), 5.0),
          "3b - Soustraction");

    const Cartesien quotient = a / 2.0;
    check(proche(quotient.getX(), 3.0) && proche(quotient.getY(), 2.0),
          "3c - Division par un reel");
#endif

#if STEP >= 4
    Groupe<Cartesien> groupe;
    check(groupe.size() == 0 && groupe.begin() == groupe.end(),
          "4a - Groupe vide");

    groupe.ajouter(Cartesien(1.0, 2.0));
    groupe.ajouter(Cartesien(3.0, 4.0));

    Groupe<Cartesien>::iterator it = groupe.begin();
    *it = Cartesien(5.0, 6.0);

    const Groupe<Cartesien>& lecture = groupe;
    Groupe<Cartesien>::const_iterator ci = lecture.begin();
    check(lecture.size() == 2 && proche(ci->getX(), 5.0),
          "4b - Ajout et modification via iterator");

    ++ci;
    check(ci != lecture.end() && proche(ci->getY(), 4.0),
          "4c - Parcours avec const_iterator");

    static_assert(
        std::is_same_v<Groupe<Cartesien>::value_type, Cartesien>);
#endif

#if STEP >= 5
    Groupe<Direction> directions;
    directions.ajouter(Direction(2.0, 0.0));
    directions.ajouter(Direction(2.0, pi / 2.0));

    const auto m1 = moyenne(directions);
    static_assert(std::is_same_v<decltype(m1), const Direction>);
    check(proche(m1.getNorme(), std::sqrt(2.0))
              && proche(m1.getAngle(), pi / 4.0),
          "5a - Moyenne de Groupe<Direction>");

    const std::vector<Cartesien> vec{
        Cartesien(2.0, 4.0), Cartesien(6.0, 8.0)
    };
    const auto m2 = moyenne_generique(vec);
    check(proche(m2.getX(), 4.0) && proche(m2.getY(), 6.0),
          "5b - Moyenne generique de vector");

    const std::forward_list<Direction> liste{
        Direction(2.0, 0.0), Direction(2.0, pi / 2.0)
    };
    const auto m3 = moyenne_generique(liste);
    check(proche(m3.getNorme(), std::sqrt(2.0))
              && proche(m3.getAngle(), pi / 4.0),
          "5c - Moyenne generique de forward_list");

    const auto m4 = moyenne_generique(directions);
    check(proche(m4.getNorme(), std::sqrt(2.0))
              && proche(m4.getAngle(), pi / 4.0),
          "5d - Moyenne generique de Groupe");

    const Groupe<Cartesien> vide;
    const auto zero = moyenne_generique(vide);
    check(proche(zero.getX(), 0.0) && proche(zero.getY(), 0.0),
          "5e - Moyenne d'un groupe vide");
#endif

#if STEP >= 6
    Groupe<Direction> gd;
    gd.ajouter(Direction(3.0, 3.0 * pi / 4.0));
    gd.ajouter(Direction(2.0, 0.0));
    rotate(gd, pi / 2.0);

    auto id = gd.begin();
    check(proche(id->getNorme(), 3.0)
              && proche(id->getAngle(), -3.0 * pi / 4.0),
          "6a - Rotation et normalisation de Direction");

    ++id;
    check(proche(id->getNorme(), 2.0) && proche(id->getAngle(), pi / 2.0),
          "6b - Rotation du deuxieme element");

    Groupe<Cartesien> gc;
    gc.ajouter(Cartesien(3.0, 4.0));
    rotate(gc, pi / 2.0);

    const auto ic = gc.begin();
    check(proche(ic->getX(), -4.0) && proche(ic->getY(), 3.0),
          "6c - Rotation de Cartesien");
#endif

    std::cout << "Tous les tests jusqu'a l'etape " << STEP
              << " sont passes.\n";
}