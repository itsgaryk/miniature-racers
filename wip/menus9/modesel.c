/* Menu callbacks that set up the chosen game mode. */
#include "menus9.h"

void sub_461350(void)
{
}

void sub_461360(void)
{
    g_473580->field_6A = 1;
    g_473580->field_6D = 0;
    g_473580->field_6C = 10;
}

void sub_461380(void)
{
    sub_450F60(g_473580->field_8A);
    g_473580->field_6A = 1;
    g_473580->field_6D = 0;
    g_473580->field_6C = 12;
}

void sub_4613B0(void)
{
    sub_450F60(g_473580->field_8A);
    g_473580->field_6D = 1;
    g_473580->field_6C = 12;
}

void sub_4613E0(void)
{
    sub_450F60(g_473580->field_8A);
    g_473580->field_6D = 2;
    g_473580->field_6C = 12;
}

void sub_461410(void)
{
    g_5191A0 = 0;
    g_520088 = 1;
    g_473580->field_2977 = g_473580->slots[0].field_A;
    g_473580->field_6C = 1;
    g_473580->field_6B = 3;
    sub_408F90();
}

void sub_461450(void)
{
    g_520088 = 1;
    g_5191A0 = 0;
    g_473580->field_2977 = g_473580->slots[0].field_A;
    g_473580->field_6C = 0;
    g_473580->field_6B = 3;
    sub_408F90();
}

void sub_461490(void)
{
    g_5191A0 = 0;
    g_520088 = 1;
    g_473580->field_2977 = g_473580->slots[0].field_A;
    g_473580->field_6C = 2;
    g_473580->field_6B = 3;
    sub_408F90();
}

void sub_4614D0(void)
{
    g_473580->field_6C = 3;
    sub_408F90();
}

void sub_4614E0(void)
{
    sub_450F60(g_473580->field_8A);
    g_473580->field_6D = 3;
    g_473580->field_6C = 7;
    g_473580->field_6B = 3;
    g_5191A0 = 0;
    g_51919C = 1;
}

void sub_461530(void)
{
    g_473580->field_6D = 1;
    g_473580->field_6C = 4;
    sub_408F90();
}

void sub_461550(void)
{
    g_473580->field_6D = 1;
    g_473580->field_6C = 3;
    sub_408F90();
}

void sub_461570(void)
{
    g_473580->field_6C = 5;
    g_473580->field_6B = 3;
    sub_408F90();
}

void sub_461590(void)
{
    g_473580->field_6C = 6;
    g_473580->field_6B = 3;
    sub_408F90();
}

void sub_4615B0(void)
{
    sub_450F60(g_473580->field_8A);
    g_473580->field_6C = 8;
    g_473580->field_6D = 3;
    g_473580->field_6B = 3;
    sub_408F90();
}

void sub_4615F0(void)
{
    sub_450F60(g_473580->field_8A);
    g_473580->field_6C = 9;
    g_473580->field_6D = 3;
    g_473580->field_6B = 3;
    sub_408F90();
}

void sub_461630(void)
{
    sub_450F60(g_473580->field_8A);
    g_5191A0 = 0;
    g_473580->field_6A = 1;
    g_51919C = 0;
    g_52008C = 1;
}

void sub_461670(void)
{
    g_520084 = 0;
}

void sub_461680(void)
{
    g_520084 = 1;
    sub_450F60(g_473580->field_8A);
}

void sub_4616A0(void)
{
    sub_450F60(g_473580->field_8A);
    g_5191A0 = 0;
    g_473580->field_6A = 1;
    g_473580->field_6D = 0;
    g_473580->field_6C = 11;
    g_51919C = 1;
}

void sub_4616E0(void)
{
    sub_450F60(g_473580->field_8A);
    g_473580->field_6D = 4;
    g_473580->field_6A = 1;
    g_473580->field_6C = 12;
    g_473580->field_70 = 0;
    g_473580->field_89 = 0;
}

void sub_461730(void)
{
    g_473580->field_6E = 0;
    g_473580->field_89 = 1;
}

void sub_461750(void)
{
    g_5191A0 = 0;
    g_520088 = 1;
    sub_408F90();
}
