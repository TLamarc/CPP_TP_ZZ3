#include <iostream>


class ObjetGraphique {
private:
    int x, y;

public:
    static int nb;

    ObjetGraphique(int x, int y):x(x), y(y){
        nb++;
    }

    // 新增拷贝构造函数：复制一个图形时，也要让 nb 加 1。
    // ObjetGraphique(const ObjetGraphique& autre)
    //     : ObjetGraphique(autre.x, autre.y) {}
    ObjetGraphique(const ObjetGraphique& autre) : ObjetGraphique(autre.x, autre.y){}
    // 把上一行替换成下面这行（C++17）：
    // inline static int nb = 0;

    int getX() const{
        return x;
    }
    int getY() const{
        return y;
    }
    // 把上面两行替换为：
    // int getX() const { return x; }
    // int getY() const { return y; }

    static int getNombreForme(){
        return nb;
    }

    virtual void tracer() const = 0;
    // 把上一行替换为无参纯虚函数：
    // virtual void tracer() const = 0;

    // 新增虚析构函数：main() 通过基类指针删除圆，计数要减 1。
    // virtual ~ObjetGraphique() {
    //     nb--;
    // }
    virtual ~ObjetGraphique(){
        nb--;
    }
};
int ObjetGraphique::nb = 0;
class Rectangle : public ObjetGraphique{
private:
    int largeur;
    int hauteur;
    // 新增矩形自己的属性：
    // int largeur;
    // int hauteur;

public:
    // 新增构造函数：坐标交给基类，宽和高由矩形初始化。
    // Rectangle(int x, int y, int largeur, int hauteur)
    //     : ObjetGraphique(x, y), largeur(largeur), hauteur(hauteur) {}
    Rectangle(int x, int y, int largeur, int hauteur): ObjetGraphique(x, y), largeur(largeur), hauteur(hauteur){
    }
    void tracer() const override{
        std::cout << "Rectangle" << std::endl;
    }
    // 把上面整个 tracer() 替换为：
    // void tracer() const override {
    //     std::cout << "Rectangle en (" << getX() << ", " << getY()
    //               << "), dimensions " << largeur << " x " << hauteur << '\n';
    // }
};

class Cercle : public ObjetGraphique{
private:
    int rayon;
    // 新增圆自己的属性：
    // private:
    //     int rayon;

public:
    // 新增构造函数：
    // Cercle(int x, int y, int rayon)
    //     : ObjetGraphique(x, y), rayon(rayon) {}
    Cercle(int x, int y, int rayon) : ObjetGraphique(x, y), rayon(rayon){
    }
    void tracer() const override{
        std::cout << "Cercle" << std::endl;
    }
    // 把上面整个 tracer() 替换为：
    // void tracer() const override {
    //     std::cout << "Cercle en (" << getX() << ", " << getY()
    //               << "), rayon " << rayon << '\n';
    // }
};

int main() {
    std::cout << "Nombre de formes : "
              << ObjetGraphique::getNombreForme() << '\n';

    {
        Rectangle rectangle(1, 2, 8, 4);
        Rectangle copie = rectangle;

        ObjetGraphique* forme = new Cercle(3, 5, 6);
        forme->tracer();
        copie.tracer();

        std::cout << "Nombre de formes : "
                  << ObjetGraphique::getNombreForme() << '\n';

        delete forme;

        std::cout << "Nombre de formes : "
                  << ObjetGraphique::getNombreForme() << '\n';
    }

    std::cout << "Nombre de formes : "
              << ObjetGraphique::getNombreForme() << '\n';
}