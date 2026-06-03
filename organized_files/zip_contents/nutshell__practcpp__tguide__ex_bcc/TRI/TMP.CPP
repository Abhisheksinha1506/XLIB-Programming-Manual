#include <iostream.h>
const float triangle(const float width, const float height)
{
    float area; // area of the triangle 

    area = width * height / 2.0;
    return (area);
}

main()
{
   const float foo = triangle(1.0, 2.0);

   cout << "foo " << foo << '\n';
   return (0);
}
