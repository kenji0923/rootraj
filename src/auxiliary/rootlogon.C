#include <TInterpreter.h>
#include <TSystem.h>


/**
 * Add the content of rootlogon() to your function in rootlogon.C.
 *
 * This is only needed to consume an installed rootraj package from the
 * interpreter (then `#include <rootraj/rootraj.h>` for the installed interpreter
 * wrapper at src/rootraj.h).  When rootraj lives as a sub-directory of your
 * analysis tree, just `#include "rootraj/rootraj.h"` directly; no include path
 * setup is required because that header pulls sources in by relative path.
 */
void rootlogon()
{
    /**
     * Modify this to the installed path of rootraj.
     */
    const char* rootraj_include_path = "-I/usr/local/include/rootraj";

    gInterpreter->AddIncludePath(rootraj_include_path);
    gSystem->AddIncludePath(rootraj_include_path);
}
