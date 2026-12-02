// FLAGS: /O2 /Ob1 /G5
/* BIND-DDKCRT-ROUTE: C rendering of the __getptd shim (mashedmod/src/mashed_re/Match/PortTop_DdkCrt.cpp ddkcrt__getptd)
   for the equiv.py verdict line of its PROVISIONAL.tsv row. Not compiled into any exe. */
__declspec(thread) unsigned int s_ddkcrtPtd[0x88 / 4] = {0u, 0u, 0u, 0u, 0u, 1u};
// MATCH: 0x004a8828 FUN_004a8828
void *FUN_004a8828(void)
{
    return s_ddkcrtPtd;
}
