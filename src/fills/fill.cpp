#include "fill.hpp"

namespace pet 
{
    bool Fill::colorsMatch(const RGBColor& color1, const RGBColor& color2, double tolerance) const {
      
      double Rdiff=std::abs(color1.red-color2.red);
      double Gdiff=std::abs(color1.green-color2.green);
      double Bdiff=std::abs(color1.blue-color2.blue);

      if(Rdiff>tolerance || Gdiff>tolerance || Bdiff>tolerance){
        return false;
      }
      return true;


    }

}
