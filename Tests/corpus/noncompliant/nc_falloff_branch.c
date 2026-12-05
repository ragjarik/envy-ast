/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_falloff_branch.c
* Description: Non-compliant case for MISRA C:2025 Rule 17.4 (R018).
********************************************************************************
*/

/* R018 non-compliant: only the positive branch returns; the rest falls off.
   Reaching the end with a live return earlier would also have tripped Rule 15.5,
   which MISRA C:2025 has disapplied and envy-ast therefore does not report. */
static int positive_flag(int x);            //@ R207 R207
static int positive_flag(int x)   //@ //@ R018 R207 R207
{
    if (x > 0)
    {
        return 1;
    }
}
