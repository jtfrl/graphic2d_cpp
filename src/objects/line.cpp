#include "line.hpp"
#include <cmath>

namespace pet
{
    void Line::drawObject(Canvas &canvas, RGBColor color, DrawMethod method) {
         int x=start.x();
        int y=start.y();
      
        int dx = end.x() - start.x();
        int dy = end.y() - start.y();

        // passos: cada eixo precisa ser verificado conforme a linha avança tanto em x como em y
            int sx=(dx >=0)?1:-1;
            int sy=(dy >=0)?1:-1;

        canvas.add(Pixel(x,y), color);

        switch(method){
             

            case DrawMethod::Bresenhan:{
                dx=abs(dx);
                 dy=-abs(dy);

                int d=dx+dy;
                while(x!=end.x() || y!=end.y()){

                    int d2=2*d; //otimização

                    if (d2 >= dy) {
                        x +=sx;
                        d+=dy;
                    }
                    
                    if (d2 <= dx){
                        //movimento no eixo y
                        d+=dx;
                        y+=sy;

                    }

                canvas.add(Pixel(x,y), color);
                }
              break;
            }

            case DrawMethod::BresenhanMidPoint:{
               

            }
        }
}
}