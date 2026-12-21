// Tests all classes and dialogs, used to measure the code coverage
#include <cstdlib>
#include <iostream>
#include <set>
#include <string>
#include <vector>

#include <QApplication>
#include <QComboBox>
#include <QKeyEvent>
#include <QPushButton>
#include <QSpinBox>
#include <QTimer>

#include "lizardpaperrockscissorsspock.h"
#include "lizardpaperrockscissorsspockmenudialog.h"
#include "lizardpaperrockscissorsspocksimulation.h"
#include "qtlizardpaperrockscissorsspockmaindialog.h"
#include "qtlizardpaperrockscissorsspockmenudialog.h"
#include "qtlizardpaperrockscissorsspockwidget.h"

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

void test_does_beat()
{
  ribi::TestLizardPaperRockScissorsSpock();
  using Lprss = ribi::LizardPaperRockScissorsSpock;
  check(ribi::DoesBeat(Lprss::rock, Lprss::scissors), "Rock crushes scissors");
  check(!ribi::DoesBeat(Lprss::scissors, Lprss::rock), "Scissors do not beat rock");
}

void test_simulation()
{
  using Simulation = ribi::lprss::Simulation;
  for (const auto init: {Simulation::Init::random, Simulation::Init::vertical_bands})
  {
    Simulation s(20, 30, init);
    check(s.GetInitialization() == init, "GetInitialization");
    check(s.GetGrid().size() == 30, "The grid has the height");
    check(s.GetGrid()[0].size() == 20, "The grid has the width");
    std::set<ribi::LizardPaperRockScissorsSpock> types;
    for (const auto& row: s.GetGrid()) { types.insert(row.begin(), row.end()); }
    check(types.size() == 5, "All five types are present at the start");
    s.Next();
    check(s.GetGrid().size() == 30, "The grid keeps its size");
  }
}

void test_menu_dialog()
{
  ribi::lprss::MenuDialog d;
  for (const std::string arg: {"--about", "--help", "--history", "--licence", "--version"})
  {
    check(d.Execute( {"LizardPaperRockScissorsSpock", arg} ) == 0, "Command-line argument " + arg);
  }
  check(d.Execute( {"LizardPaperRockScissorsSpock"} ) == 0, "Without arguments, show the help");
}

/// Close every modal dialog regularly, so that a modal dialog does not block the test
void close_modal_dialogs_regularly()
{
  QTimer * const timer = new QTimer(qApp);
  QObject::connect(timer, &QTimer::timeout, []()
    {
      if (QWidget * const w = QApplication::activeModalWidget()) { w->close(); }
    }
  );
  timer->start(200);
}

void press_key(QWidget& w, const Qt::Key key)
{
  QKeyEvent e(QEvent::KeyPress, key, Qt::NoModifier);
  QApplication::sendEvent(&w, &e);
}

void test_qt_widget()
{
  QtLizardPaperRockScissorsSpockWidget w(30, 20, QtLizardPaperRockScissorsSpockWidget::Init::vertical_bands);
  w.show();
  w.repaint();
  w.SetAll(40, 30, QtLizardPaperRockScissorsSpockWidget::Init::random);
  QApplication::processEvents();
  w.repaint();
  check(w.isVisible(), "The widget is shown");
}

void test_qt_main_dialog()
{
  QtLizardPaperRockScissorsSpockMainDialog d;
  d.show();
  d.findChild<QSpinBox*>("box_width")->setValue(50);
  d.findChild<QSpinBox*>("box_height")->setValue(40);
  QComboBox * const box = d.findChild<QComboBox*>("box_initialization_type");
  for (int i = 0; i != box->count(); ++i) { box->setCurrentIndex(i); }
  check(box->count() == 2, "Two initialization types");
}

void test_qt_menu_dialog()
{
  ribi::QtLizardPaperRockScissorsSpockMenuDialog d;
  d.show();
  d.findChild<QPushButton*>("button_about")->click();
  d.findChild<QPushButton*>("button_start")->click();
  press_key(d, Qt::Key_A);
  check(d.isVisible(), "Another key does not close the menu");
  press_key(d, Qt::Key_Escape);
  check(!d.isVisible(), "Escape closes the menu");
  d.show();
  d.findChild<QPushButton*>("button_quit")->click();
  check(!d.isVisible(), "Quit closes the menu");
}

} //~namespace

int main(int argc, char * argv[])
{
  test_does_beat();
  test_simulation();
  test_menu_dialog();

  QApplication app(argc, argv);
  close_modal_dialogs_regularly();
  test_qt_widget();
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
