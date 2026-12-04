// Entetes //---------------------------------------------------------------------------------------
#include <iostream>
#include <complexe.hpp>

// Fonction principale //---------------------------------------------------------------------------
int main(void) {
 complexe_t::stats();

 std::cout << std::endl << "complexe_t c1(1,2);" << std::endl;
 complexe_t c1(1,2);
 complexe_t::stats();

 std::cout << std::endl << "complexe_t c2(3,4);" << std::endl;
 complexe_t c2(3,4);
 complexe_t::stats();

 std::cout << std::endl << "complexe_t c3(c1);" << std::endl;
 complexe_t c3(c1);
 complexe_t::stats();

 std::cout << std::endl << "complexe_t c4(std::move(c2));" << std::endl;
 complexe_t c4(std::move(c2));
 complexe_t::stats();

 std::cout << std::endl << "c3=c1;" << std::endl;
 c3=c1;
 complexe_t::stats();

 std::cout << std::endl << "c4=complexe_t(5,6);" << std::endl;
 c4=complexe_t(5,6);
 complexe_t::stats();

 return 0;
}

// Fin //-------------------------------------------------------------------------------------------
/*
constructeur ad hoc 1

constructeur ad hoc 1

constructeur de copie 1

constructeur de movement 1

affectation par copie 1

affectation par movement 1
constructeur ad hoc
*/