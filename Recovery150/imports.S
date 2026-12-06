	.set noreorder

#include "pspimport.s"

// Build files
// SysclibForUser_XXXX.o

	IMPORT_START "SystemCtrlForUser",0x40090000
	IMPORT_FUNC_WITH_ALIAS  "SystemCtrlForUser",0x4C0FE24C,malloc,user_malloc
	IMPORT_FUNC_WITH_ALIAS  "SystemCtrlForUser",0xA65E8BC4,free,user_free
	IMPORT_FUNC_WITH_ALIAS  "SystemCtrlForUser",0xB19C939A,memalign,user_memalign
