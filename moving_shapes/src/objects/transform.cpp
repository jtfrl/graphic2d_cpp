#include "transform.hpp"
#include "common.hpp"


namespace pet {
    Transform::Transform() : mat() {}                   //< Construtor padrão (obs: a matriz já vem como identidade)
    Transform::Transform(const Mat3& mat) : mat(mat) {} //< Construtor parametrizado
    
    void Transform::rotate(double degrees, Point2 axis)
    {

        double radians = degrees * (M_PI/180.); //< Conversão do ângulo para radianos (utilize ele para as funções trigonométricas)

        Mat3 rotMat=Mat3(std::cos(radians), -std::sin(radians),0.,
                         std::sin(radians), std::cos(radians), 0.,
                        0., 0., 1
                    ); //< Matriz de rotação 
    
        /*TODO: Definir a matriz rotMat*/

        int dx=axis.x();
        int dy=axis.y();

        Mat3 toOrigin = Mat3(1.,0.,-axis.x(),
                            0.,1.,-axis.y(),
                            0.,0.,1.); //< Matriz de translação do 'ponto' para o 'axis'   

        /*TODO: Definir a matriz toOrigin*/

        Mat3 fromOrigin = Mat3(1.,0.,axis.x(),
                            0.,1.,axis.y(),
                            0.,0.,1.);//< Matriz de translação do 'axis' de volta para o 'ponto'

        /*TODO: Definir a matriz fromOrigin*/
        
        Mat3 pivot=fromOrigin*rotMat*toOrigin; /* = TODO: Compor as matrizes. >CUIDADO COM A ORDEM<*/;  //< Composição entre as 3 transformações
        this->mat = mat * pivot;
    }

    // Essa função vai mover um ponto (x, y) para (x + delta.x, y + delta.y). 
    //
    // Caso queira um desafio, recomendo fazer o seguinte: 
    // 1. Receber como parâmetro apenas umum "Point2 reference".
    // 2. Fazer a matriz ir do ponto original para a "reference".
    // Parece a mesma coisa, mas é um pouco diferente, já que na função atual fazemos o ponto mover por um delta, mas a ideia é fazer o ponto mover PARA um lugar
    //
    // Ex: 
    // Point2 ponto_para_transformar; < ponto(x1, y1)
    // Point2 ponto_de_referencia;    < ponto (x2, y2)
    // A translate atual faz o ponto_para_transformar final ser (x1 + x2, y1 + y2)
    // A translate do desafio faz o ponto_para_transformar final ser (x2, y2)
    //
    void Transform::translate(Point2 delta)
    {

        Mat3 transMat = Mat3();
        transMat(0,2)=delta.x();
        transMat(1,2)=delta.y();
        
        this->mat = mat * transMat;
    }

    void Transform::scale(double deltax, double deltay, Point2 axis)
    {
        Mat3 scaleMat = Mat3();//< Adicionar o fator de 's' para a escala
        scaleMat(0,0)=deltax;
        scaleMat(1,1)=deltay;


        Mat3 toOrigin = Mat3(  1.,0.,-axis.x(),
                            0.,1., -axis.y(),
                            0.,0.,1.); //< Matriz de translação do 'ponto' para o 'axis'   


        Mat3 fromOrigin = Mat3(  1.,0.,axis.x(),
                            0.,1., axis.y(),
                            0.,0.,1.); ;//< Matriz de translação do 'axis' de volta para o 'ponto'

     //< Composição entre as 3 transform

        Mat3 pivot=fromOrigin*scaleMat*toOrigin; /* = TODO: Compor as matrizes. >CUIDADO COM A ORDEM<*/;  //< Composição entre as 3 transformações
        this->mat = mat * pivot;
    }
    
    /// EXTRA
    void Transform::shearX(double s, Point2 axis)
    {
        Mat3 shearMat = Mat3();//< Adicionar o fator de 's' para o cisalhamento
        shearMat(0,0)=1.;
        shearMat(0,1)=s;
        shearMat(1,0)=0.;
        shearMat(1,1)=1.;


        Mat3 toOrigin =  Mat3(  1.,0.,-axis.x(),
                            0.,1., -axis.y(),
                            0.,0.,1.); ; 

        Mat3 fromOrigin =  Mat3(  1.,0.,axis.x(),
                            0.,1., axis.y(),
                            0.,0.,1.); ;
    
        Mat3 pivot=fromOrigin*shearMat*toOrigin; /* = TODO: Compor as matrizes. >CUIDADO COM A ORDEM<*/;  //< Composição entre as 3 transformações

        this->mat = mat * pivot;
    }


    void Transform::shearY(double s, Point2 axis)
    {
       Mat3 shearMat = Mat3();
        shearMat(0,0)=1.;
        shearMat(0,1)=0;
        shearMat(1,0)=s;
        shearMat(1,1)=1.; // dessa forma, a transformação terá na 2a. coord. algo como y+s*x

       Mat3 toOrigin =  Mat3(  1.,0.,-axis.x(),
                            0.,1., -axis.y(),
                            0.,0.,1.); ; //< Matriz de translação do 'ponto' para o 'axis'   

        Mat3 fromOrigin =  Mat3(  1.,0.,axis.x(),
                            0.,1., axis.y(),
                            0.,0.,1.); ;
    
        Mat3 pivot=fromOrigin*shearMat*toOrigin; /* = TODO: Compor as matrizes. >CUIDADO COM A ORDEM<*/;  //< Composição entre as 3 transformações

        this->mat = mat * pivot;
    }

    /// EXTRA
    void Transform::reflectX()
    {
        Mat3 reflectMat = Mat3();
        reflectMat(0,0)=-1.0;
        reflectMat(1,1)=1.0;

        this->mat = mat * reflectMat;
    }

    /// EXTRA
    void Transform::reflectY()
    {
        Mat3 reflectMat = Mat3();
        reflectMat(0,0)=1.0;
        reflectMat(1,1)=-1.0;
        /*TODO: Adicionar o fator de reflexão pelo eixo Y na matriz de reflexão*/

        this->mat = mat * reflectMat;
    }

    /// EXTRA
    void Transform::reflect(Point2 axis)
    {
        Mat3 reflectMat = Mat3();
        reflectMat(0,0)=-1.0;
        reflectMat(1,1)=-1.0;


         Mat3 toOrigin =  Mat3(  1.,0.,-axis.x(),
                            0.,1., -axis.y(),
                            0.,0.,1.); 

        Mat3 fromOrigin =  Mat3(  1.,0.,axis.x(),
                            0.,1., axis.y(),
                            0.,0.,1.); 
    
        Mat3 pivot=fromOrigin*reflectMat*toOrigin;
        this->mat = mat*pivot;
    }

    Point2 Transform::operator*(const Point2& p) const
    {
       Point3 point=Point3(static_cast<double>(p.x()), static_cast<double>(p.y()),1); //< Ponto 'p' representado por coordenadas homogêneas
        
       // o 1 na última coordenada serve para conservar a coordenada de z no R³

       point=this->mat*point;
        /*TODO: Aplicar a matriz no ponto 'point'*/
        
        /*Transformar o Ponto 'point' de volta para o tipo Point2*/
        Point2 finalP=Point2(std::round(point.x()), std::round(point.y())); //< Ponto 'p' após a transformação
        return finalP;
    }

    Transform Transform::operator*(const Transform& t) const
    {
        return Transform(this->mat*t.mat);
    }

}