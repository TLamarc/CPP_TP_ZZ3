#ifndef ENSEMBLE_HPP
#define ENSEMBLE_HPP

#include <cstddef>
#include <vector>

#include "algebrique.hpp"
#include "complexe.hpp"
#include "polaire.hpp"

class Ensemble {
private:
	using elements_t = std::vector<Complexe *>;
	elements_t elements_;

public:
	using iterator = elements_t::iterator;
	using const_iterator = elements_t::const_iterator;

	void ajouter(Complexe &c);

	std::size_t size() const { return elements_.size(); }

	iterator begin() { return elements_.begin(); }
	iterator end() { return elements_.end(); }

	const_iterator begin() const { return elements_.begin(); }
	const_iterator end() const { return elements_.end(); }
};

Algebrique moyenne(const Ensemble & ens);

struct MoyenneAlgebrique {
	Algebrique operator()(const Ensemble & ens) const;
};

struct MoyennePolaire {
	Polaire operator()(const Ensemble & ens) const;
};

#endif
