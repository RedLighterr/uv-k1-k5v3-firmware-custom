/* Host tests: the CTCSS / DCS tables come from the generated assets, as on
 * the radio (run.sh writes /tmp/cssscan_assets.bin). */
#include <stdio.h>
#include <stdlib.h>
static tab_t host_tab;
static void load_tables(void)
{
    FILE *f = fopen("/tmp/cssscan_assets.bin", "rb");
    if (!f || fseek(f, TAB_CTCSS, SEEK_SET) || fread(&host_tab, sizeof host_tab, 1, f) != 1) {
        printf("cannot read the assets\n"); exit(2);
    }
    fclose(f);
    g.tab = &host_tab;
}
