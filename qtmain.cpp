#include <algorithm>
#include <cassert>
#include <cctype>
#include <cstdlib>
#include <exception>
#include <fstream>
#include <functional>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
#include <QApplication>

#include "newickvector.h"
#include "simplifynewickmaindialog.h"
#include "qtsimplifynewickmenudialog.h"
#include "simplifynewickmaindialog.h"
#include "newick.h"
#pragma GCC diagnostic pop

int main(int argc, char* argv[])
{
  //With command-line arguments, use the command-line version
  if (argc > 1) return ribi::ToolSimplifyNewickMainDialog::RunConsole(std::vector<std::string>(argv, argv + argc));
  QApplication a(argc, argv);
  ribi::QtToolSimplifyNewickMenuDialog d;
  d.show();
  return a.exec();
}
