/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: main.cpp
* Description: envy-ast CLI entry point.
*
* Comment: Nothing but the entry point. All behaviour lives in the cli module
*          and the libraries it drives.
********************************************************************************
*/

#include <cli/cli.hpp>

int main(int argc, char** argv)
{
    return envy_ast::run_cli(argc, argv);
}
