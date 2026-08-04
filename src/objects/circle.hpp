#ifndef CIRCLE_HPP
#define CIRCLE_HPP

#include "common.hpp"
#include "canvas.hpp"
#include "object.hpp"

namespace pet{

    class Circle : public Object{
        private: //podemos usar protected aqui, mas isso seria realmente necessário se Circle fosse superclasse
            //Point2 start;
            Point2 center;
            double radius;
        public:
              /**
             * @brief Construtor parametrizado
             * @param scale Escalas x e y do objeto.
             * @param thick Grossura do objeto
             * @param center Centro do círculo
             * @param radius Raio do círculo
             */

        Circle(double radius, Point2 center,  Point2 scale=Point2(1,1), double thick=1):
        Object(scale, thick), center(center), radius(radius) {};

         /**
             * @brief Função que desenha uma linha reta no Canvas
             * @param canvas Tela que será desenhada.
             * @param color Cor da reta.
             */

        void drawObject(Canvas& canvas, RGBColor color, DrawMethod method=DrawMethod::Bresenhan) override;


    };


}

#endif
