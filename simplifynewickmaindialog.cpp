//---------------------------------------------------------------------------
/*
SimplifyNewick, tool to randomly simplify Newick phylogenies
Copyright (C) 2010-2015 Richel Bilderbeek

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.See the
GNU General Public License for more details.
You should have received a copy of the GNU General Public License
along with this program.If not, see <http://www.gnu.org/licenses/>.
*/
//---------------------------------------------------------------------------
//From http://www.richelbilderbeek.nl/ToolSimplifyNewick.htm
//---------------------------------------------------------------------------
#include "simplifynewickmaindialog.h"

#include <cstdlib>
#include <ctime>
#include <iostream>
#include <memory>

#include <boost/lexical_cast.hpp>

#include "BigIntegerLibrary.hh"
#include "newick.h"
#include "newickvector.h"

std::string ribi::ToolSimplifyNewickMainDialog::SimplifyNewick(
  const std::string& s,
  const BigInteger& max_complexity)
{
  std::unique_ptr<const NewickVector> n{ new NewickVector(s) };
  while (1)
  {
    const BigInteger complexity = Newick().CalcComplexity(n->Peek());
    if (complexity <= max_complexity) return n->ToStr();
    const std::vector<std::pair<std::vector<int>,int> > v
      = Newick().GetSimplerNewicksFrequencyPairs(n->Peek());
    if (v.empty()) return n->ToStr();
    const int sum = SumSecond(v);

    const int index_chosen = std::rand() % sum;
    //std::clog << "Index chosen: " << index_chosen << '\n';
    int current_sum = 0;
    for (int i=0; ;++i)
    {
      assert(i != boost::numeric_cast<int>(v.size()));
      current_sum+=v[i].second;
      //std::clog << "Index " << i << ", sum: " << current_sum << '\n';
      if (current_sum >= index_chosen)
      {
        //std::clog << "Index " << i << " chosen\n";
        n.reset(new NewickVector(v[i].first));
        break;
      }
    }
  }
}

int ribi::ToolSimplifyNewickMainDialog::SumSecond(
  const std::vector<std::pair<std::vector<int>,int> >& v) noexcept
{
  int sum = 0;
  typedef std::pair<std::vector<int>,int> Pair;
  for(const Pair& p: v)
  {
    sum+=p.second;
  }
  return sum;
}

void ribi::ToolSimplifyNewickMainDialog::ShowProgramUse() noexcept
{
  std::cout
    << "Invalid use of SimplifyNewick\n"
    << "\n"
    << "Correct use:\n"
    << "\n"
    << "SimplifyNewick\n"
    << "SimplifyNewick [phylogeny]\n"
    << "SimplifyNewick [phylogeny] [maximum complexity]\n"
    << "\n"
    << "Example uses:"
    << "  SimplifyNewick\n"
    << "    -> start GUI mode\n"
    << "  SimplifyNewick '(((10,10),10),10)'\n"
    << "    -> simplify this phylogeny once\n"
    << "  SimplifyNewick '(((10,10),10),10)' 100\n"
    << "    -> simplify this phylogeny until complexity is lower than 100\n"
    << "\n"
    << std::endl;
}

int ribi::ToolSimplifyNewickMainDialog::RunConsole(const std::vector<std::string>& args)
{
  const int argc = static_cast<int>(args.size());
  if (argc > 3)
  {
    ShowProgramUse();
    return 1;
  }
  try
  {
    ribi::Newick().CheckNewick(args[1]);
  }
  catch (std::exception& e)
  {
    std::cerr << "Invalid Newick: " << e.what() << '\n';
    return 1;
  }
  if (argc == 3)
  {
    try
    {
      const BigInteger i(boost::lexical_cast<int>(args[2]));
      if (i <= 0)
      {
        std::cerr << "The value of complexity must be a positive integer\n";
        return 1;
      }
    }
    catch(std::exception&)
    {
      std::cerr << "The value of complexity must be an integer\n";
      return 1;
    }
  }
  //All is well
  #ifdef NDEBUG
  std::srand(std::time(0)); //RandomizeTimer();
  #endif

  const std::string s_in(args[1]);
  const BigInteger max_complexity =
    (argc == 3
    ? BigInteger(boost::lexical_cast<int>(args[2]))
    : ribi::Newick().CalcComplexity(ribi::NewickVector(s_in).Peek()) - 1);
  const std::string s_out
    = ribi::ToolSimplifyNewickMainDialog::SimplifyNewick(s_in,max_complexity);
  std::cout << s_out << '\n';
  return 0;
}
