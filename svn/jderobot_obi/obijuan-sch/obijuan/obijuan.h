/****************************************************************************/
/* Cabecera del esquema                                                     */
/****************************************************************************/

extern void obijuan_init(char *configfile);
extern void obijuan_terminate();

extern void obijuan_stop();
extern void obijuan_run(int father, int *brothers, arbitration fn);

extern void obijuan_show();
extern void obijuan_hide();
 
extern int obijuan_id; /* schema identifier */
extern int obijuan_cycle; /* ms */


