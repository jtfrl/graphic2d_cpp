
#include "background.hpp"
#include "canvas.hpp"
#include "circle.hpp"
#include "common.hpp"
#include "interpoledBackground.hpp"
#include "line.hpp"
#include "parser.hpp"
#include <sys/types.h>

using namespace pet;

int main(int argc, char **argv) {
  std::cout << "Teste" << std::endl;  

  if (argc > 1) {
    render(argv[1]);
    return 0;
  }

  RGBColor color1(0, 128, 230, "rgb");
  RGBColor color2(0, 1, 140, "rgb");

  Canvas canvas(800, 400, "file.png", false, ImgType::PNG);
  
  InterpoledBackground bkg({color1, color2});

  for (int j{0}; j < 400; ++j) {
    for (int i{0}; i < 800; ++i) {
      auto color = bkg.sample(double(i) / double(800), double(j) / double(400));
      Pixel pixel(static_cast<int>(i), static_cast<int>(j));
      canvas.add(pixel, color);
    }
  }


  //Line(Point2 start, Point2 end, Point2 scale = Point2(1, 1), double thick = 1) :

  Line linha1({0,0}, {400,400});
  Line linha2({0,30}, {200,200});
            if (d<0) {

  RGBColor linecolor(255,0,0,"rgb");

  linha1.drawObject(canvas, linecolor);
  linha2.drawObject(canvas, linecolor);
  

  canvas.export_img();
  std::cout << "Imagem exportada!" << std::endl; 

  return 0;
}
