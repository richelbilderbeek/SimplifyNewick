// Tests all classes and dialogs, used to measure the code coverage
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

#include <QApplication>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QTimer>

#include "BigIntegerLibrary.hh"
#include "qtsimplifynewickmaindialog.h"
#include "qtsimplifynewickmenudialog.h"
#include "simplifynewickmaindialog.h"
#include "simplifynewickmenudialog.h"

namespace {

int n_errors = 0;

void check(const bool condition, const std::string& description)
{
  if (!condition)
  {
    std::cerr << "Test failed: " << description << '\n';
    ++n_errors;
  }
}

void test_simplify()
{
  using ribi::ToolSimplifyNewickMainDialog;
  check(ToolSimplifyNewickMainDialog::SimplifyNewick("(1,1)", BigInteger(1000)) == "(1,1)", "A simple Newick needs no simplification");
  check(ToolSimplifyNewickMainDialog::SimplifyNewick("((10,10),10)", BigInteger(1)) != "((10,10),10)", "A Newick is simplified");
}

void test_console()
{
  using ribi::ToolSimplifyNewickMainDialog;
  const std::string p = "SimplifyNewick";
  check(ToolSimplifyNewickMainDialog::RunConsole( { p, "a", "b", "c" } ) == 1, "Too many arguments");
  check(ToolSimplifyNewickMainDialog::RunConsole( { p, "nonsense" } ) == 1, "Invalid Newick");
  check(ToolSimplifyNewickMainDialog::RunConsole( { p, "((10,10),10)", "nonsense" } ) == 1, "Invalid complexity");
  check(ToolSimplifyNewickMainDialog::RunConsole( { p, "((10,10),10)", "-1" } ) == 1, "Negative complexity");
  check(ToolSimplifyNewickMainDialog::RunConsole( { p, "((10,10),10)", "100" } ) == 0, "Simplify to a complexity");
  check(ToolSimplifyNewickMainDialog::RunConsole( { p, "((10,10),10)" } ) == 0, "Simplify once");
}

void test_menu_dialog()
{
  ribi::ToolSimplifyNewickMenuDialog d;
  check(d.Execute( { "SimplifyNewick" } ) == 0, "No command-line interface");
  check(d.Execute( { "SimplifyNewick", "nonsense" } ) == 1, "No command-line interface");
  check(!d.GetVersionHistory().empty(), "Version history");
}

void close_modal_dialogs_regularly()
{
  QTimer * const timer = new QTimer;
  QObject::connect(timer, &QTimer::timeout,
    []()
    {
      if (QWidget * const w = QApplication::activeModalWidget()) { w->close(); }
    }
  );
  timer->start(100);
}

void test_qt_main_dialog()
{
  ribi::QtToolSimplifyNewickMainDialog d;
  QLineEdit * const edit_newick = d.findChild<QLineEdit*>("edit_newick");
  QLineEdit * const edit_max_complexity = d.findChild<QLineEdit*>("edit_max_complexity");
  QPushButton * const button = d.findChild<QPushButton*>("button_start");
  edit_newick->setText("nonsense");
  check(!button->isEnabled(), "Cannot simplify an invalid Newick");
  edit_newick->setText("((10,10),10)");
  edit_max_complexity->setText("nonsense");
  check(!button->isEnabled(), "Cannot simplify to an invalid complexity");
  edit_max_complexity->setText("-1");
  check(!button->isEnabled(), "Cannot simplify to a negative complexity");
  edit_max_complexity->setText("1000000");
  check(button->isEnabled(), "Can simplify");
  edit_max_complexity->setText("10");
  button->click();
  check(d.findChild<QPlainTextEdit*>("text_output")->toPlainText().contains("Newick found"), "Simplified");
}

void test_qt_menu_dialog()
{
  ribi::QtToolSimplifyNewickMenuDialog d;
  d.show();
  d.findChild<QPushButton*>("button_about")->click();
  d.findChild<QPushButton*>("button_start")->click();
  d.findChild<QPushButton*>("button_quit")->click();
  check(!d.isVisible(), "Quit closes the menu");
}

} //~namespace

int main(int argc, char * argv[])
{
  test_simplify();
  test_console();
  test_menu_dialog();

  QApplication app(argc, argv);
  close_modal_dialogs_regularly();
  test_qt_main_dialog();
  test_qt_menu_dialog();

  if (n_errors != 0)
  {
    std::cerr << n_errors << " test(s) failed\n";
    return EXIT_FAILURE;
  }
  std::cout << "All tests passed\n";
  return EXIT_SUCCESS;
}
