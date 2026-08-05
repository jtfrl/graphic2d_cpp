#include "floodFill.hpp"
#include "common.hpp"
#include <cstdlib>
#include <stack>
namespace pet{
    
    void FloodFill::fill(Canvas& canvas, const Pixel& seed, const RGBColor& fillColor){
      auto or_color_optional= canvas.pixel(seed); //cor original do fundo
      RGBColor or_color;

      if(or_color_optional.has_value()){ or_color=or_color_optional.value();}
      else{return;}

      // *** outra opção seria o condicional com a !orcoloroptional ***

      if(colorsMatch(or_color,fillColor)){return;} // poderíamos ter Fill:: para controlador, mas a herança já existe

      // Pilha de cores a ser usada
      std::stack<Pixel> visit_stack;
      visit_stack.push(seed);
      while(!visit_stack.empty()){
        // topo da pilha: cor usada
        Pixel to_visit=visit_stack.top();
        visit_stack.pop();
        canvas.add(to_visit, fillColor);


          // procura pelos limites: nas quatro direções -> ^ v <-

        auto up_color=canvas.pixel(Pixel{to_visit.x(), to_visit.y()-1});
        /*Adicione todos os seus vizinhos na pilha, desde que eles tenham a mesma cor que a cor original*/

        if(up_color.has_value() && colorsMatch(or_color, up_color.value())){
          visit_stack.push(Pixel{to_visit.x(), to_visit.y()-1});
        }

        auto down_color=canvas.pixel(Pixel{to_visit.x(), to_visit.y()+1});

        if(down_color.has_value() && colorsMatch(or_color, down_color.value())){
            visit_stack.push(Pixel{to_visit.x(), to_visit.y()+1});
          }

        auto right_color=canvas.pixel(Pixel{to_visit.x()+1, to_visit.y()});

          if(right_color.has_value() && colorsMatch(or_color, right_color.value())){
            visit_stack.push(Pixel{to_visit.x()+1, to_visit.y()});
          }

        auto left_color=canvas.pixel(Pixel{to_visit.x()-1, to_visit.y()});

        if(left_color.has_value() && colorsMatch(or_color, left_color.value())){
              visit_stack.push(Pixel{to_visit.x()-1, to_visit.y()});
            }

      }
        
       
        /*Quando o loop acabar, todos os pixels da região serão da cor escolhida*/
            
      }
    
};
