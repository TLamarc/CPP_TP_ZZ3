#ifndef ENSEMBLE_HPP
#define ENSEMBLE_HPP

#include <cmath>
#include <cstddef>
#include <vector>

#include "algebrique.hpp"
#include "polaire.hpp"

template <typename T>
class Ensemble {
private:
	using elements_t = std::vector<T>;
	elements_t elements_;

public:
	using iterator = elements_t::iterator;
	using const_iterator = elements_t::const_iterator;
	using value_type = T;

	void ajouter(const T & c) { elements_.push_back(c); }

	std::size_t size() const { return elements_.size(); }
	bool empty() const { return size() == 0u; }

	iterator begin() { return elements_.begin(); }
	iterator end() { return elements_.end(); }

	const_iterator begin() const { return elements_.begin(); }
	const_iterator end() const { return elements_.end(); }
};

template <typename T>
T moyenne(const Ensemble<T> & ensemble) {
	Algebrique s;

	for (const T & c : ensemble) {
		s = s + c.versAlgebrique();
	}

	// Boucle à l'ancienne
	// for (typename Ensemble<T>::const_iterator it = std::begin(ensemble); it != std::end(ensemble); ++it) {
	// 	s = s + (*it).versAlgebrique();
	// }

	if (ensemble.empty()) return T(Algebrique(0.0, 0.0));
	return T(s / ensemble.size());
}

template <typename C>
typename C::value_type moyenne_generique(const C & e) {
	Algebrique s;

	using value_type = typename C::value_type;

	for (const value_type & c : e) {
		s = s + c.versAlgebrique();
	}

	// Boucle à l'ancienne
	// for (typename C::const_iterator it = std::begin(e); it != std::end(e); ++it) {
	// 	s = s + (*it).versAlgebrique();
	// }

	if (e.empty()) return value_type(Algebrique(0.0, 0.0));
	return value_type(s / e.size());
}

void rotate(Ensemble<Polaire> & ensemble, double theta) {
	for (Polaire & p : ensemble) {
		p.setArg(p.getArg() + theta);
	}
}

void rotate(Ensemble<Algebrique> & ensemble, double theta) {
	Algebrique r(std::cos(theta), std::sin(theta));
	for (Algebrique & a : ensemble) {
		a = a * r;
	}

	// Ou bien, si vous n'avez pas implémenté la multiplication
	// double cosTheta = std::cos(theta);
	// double sinTheta = std::sin(theta);
	//
	// for (Algebrique & a : ensemble) {
	// 	double re = a.getRe();
	// 	double im = a.getIm();
	//
	// 	a.setRe(re*cosTheta - im*sinTheta);
	// 	a.setIm(re*sinTheta + im*cosTheta);
	// }
}

template <typename T, typename U>
struct RotatePivot {
	static void apply(Ensemble<T> & ensemble, double theta, const U & pivot) {
		Algebrique pivotA = pivot.versAlgebrique();

		for (T & c : ensemble) {
			Algebrique a = c.versAlgebrique() - pivotA;
			Polaire p(a);
			p.setArg(p.getArg() + theta);
			a = p.versAlgebrique() + pivotA;
			c = T(a);
		}
	}
};

template <typename U>
struct RotatePivot<Algebrique, U> {
	static void apply(Ensemble<Algebrique> & ensemble, double theta, const U & pivot) {
		Algebrique pivotA = pivot.versAlgebrique();
		Algebrique r(std::cos(theta), std::sin(theta));

		for (Algebrique & a : ensemble) {
			a = (a - pivotA) * r + pivotA;
		}
	}
};

#endif
