// tcanvas.h

// definitions for drawing canvas

#ifndef TCANVAS_H
#define TCANVAS_H

#include <v/vcanvas.h>

#include "tchord.h"

class tCanvasPane : public vCanvasPane
{
public:
  tCanvasPane();
  virtual ~tCanvasPane();
  virtual void Clear();
  virtual void Redraw(int, int, int, int);
  virtual void Resize(int, int);
  virtual void DrawChord(strings_t strings, int draw_notes);
						     
protected:

private:
  strings_t strings;
  int drawNotes;
};
#endif
