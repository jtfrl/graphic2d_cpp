#ifndef COMMON_HPP
#define COMMON_HPP

#include <ssmath/ssmath.hpp>
#include <array>
#include <cstdio>
#include <optional>
#include <cstdint>
#include <string>
#include <iostream>
#include <vector>

using byte = uint16_t;

using std::cout;
using std::endl;

using std::array;
using std::vector;
using std::string;
using Point3 = vec3<double>;
using Mat2 = mat2<double>;
using Vec3 = vec3<double>;
using Mat3 = mat3<double>;
using Point2 = vec2<int>;
using Pixel = Point2;

// Corner indexes.
enum Corners_e {
  BOTTOM_LEFT = 0,
  TOP_LEFT,
  TOP_RIGHT,
  BOTTOM_RIGHT,
};

namespace pet {

struct RunningOptions {
	std::optional<array<Pixel,2>> crop_region;
	bool quick{false};
	bool verbose{false};
	string outfile = "";
	string scene;
};

struct RGBColor {

  double red;
  double green;
  double blue;

  // cores vem com range de 0-255 e converdtidas
  // para percentuais
  RGBColor(int r, int g, int b){
    if(r<0){
      this->red=0.;
    }
    else if(r>=255){
      this->red=1.;
    }
    else{
      this-> red=(double)r/255.;
    }
    if(g<0){
      this->green=0.;
    }
    else if(g>=255){
      this->green=1.;
    }
    else{
      this-> green=(double)g/255.;
    }
    if(b<0){
      this->blue=0.;
    }
    else if(b>=255){
      this->blue=1.;
    }
    else{
      this-> blue=(double)b/255.;
    }

  }

  // caso as informações já vierem em percentual:
  RGBColor(double red, double green, double blue){
    this->red=std::clamp(red, 0., 1.);
    this->green=std::clamp(green, 0., 1.);
    this->blue=std::clamp(blue, 0., 1.);

  }

  RGBColor(){
    this->red=this->blue=this->green=0;
  }
 
  // destrutor
  ~RGBColor()=default;


  RGBColor operator+(const double& c) const {
    RGBColor color;

    color.red=std::clamp(red+c, 0.,1.);
    color.green=std::clamp(green+c, 0.,1.);
    color.blue=std::clamp(blue+c,0.,1.);
    
    return color;
  }

  RGBColor operator*(const double& t) const {
    RGBColor color;
    color.red=std::clamp(red*t,0.,1.);
    color.green=std::clamp(green*t,0.,1.);
    color.blue=std::clamp(blue*t,0.,1.);

    return color;
  }

  RGBColor operator/(const double& t) const {
    RGBColor color;

    color.red=std::clamp(red/t,0.,1.);
    color.green=std::clamp(green/t,0.,1.);
    color.blue=std::clamp(blue/t,0.,1.);

    return color;
  }

   RGBColor operator-(const double& t) const {
    RGBColor color;
    color.red=std::clamp(red-t,0.,1.);
    color.green=std::clamp(green-t,0.,1.);
    color.blue=std::clamp(blue-t,0.,1.);

    return color;
  }

  //soma de vetor de cores a vetor de cores em RGB 

  RGBColor operator+(const RGBColor& c) const {
    return RGBColor(
      std::clamp(red+c.red, 0.,1.),
      std::clamp(green+c.green, 0.,1.),
      std::clamp(blue+c.blue, 0.,1.)
    );
  }
  RGBColor operator*(const RGBColor& c) const {
    return RGBColor(
      std::clamp(red*c.red, 0.,1.),
      std::clamp(green*c.green, 0.,1.),
      std::clamp(blue*c.blue, 0.,1.)
    );
  }
  RGBColor operator/(const RGBColor& c) const 
    {return RGBColor(
      std::clamp(red/c.red, 0.,1.),
      std::clamp(green/c.green, 0.,1.),
      std::clamp(blue/c.blue, 0.,1.)
    );
  }

  RGBColor& operator=(const RGBColor& c) {
      this->red=c.red;
      this->green=c.green;
      this->blue=c.blue;
      return *this;
    }

  bool operator==(const RGBColor& c) const {
    return this->red==c.red && 
          this->green==c.green &&
          this->blue==c.blue;
  }

  bool operator!=(const RGBColor& c) const {
    return this->red!=c.red || 
           this->green!=c.green || 
           this->blue!=c.blue;
    }

  // ideal para valores baixos
  double&  operator[](const size_t index){
    if(index == 0)return this->red;
    if(index == 1)return this->blue;
    return this->green;
  };


  //ideal para valores altos
  const double operator[](const size_t index) const{
    if(index == 0)return this->red;
    if(index == 1)return this->blue;
    return this->green;
  };


  
};

};


inline std::istream& operator>>(std::istream& is, pet::RGBColor& color) {
    /*TODO*/
    /*Essa função serve para executar coisas como
      
      cin >> color;
    
    sem precisar preencher cada campo individualmente*/
}
inline std::ostream& operator<<(std::ostream& os, const pet::RGBColor& color) {
    /*TODO*/
    /*Essa função serve para executar coisas como
      
      cout << color;
    
    sem precisar printar cada canal de cor individualmente*/
}

// namespace rt

#endif //COMMON_HPP
