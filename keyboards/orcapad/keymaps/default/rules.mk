ENCODER_MAP_ENABLE = yes
ifdef QUANTUM_PAINTER_LVGL_INTEGRATION
SRC += lv_orcapad.c
SRC += \
	lv_font_vt323_8.c \
	lv_font_vt323_10.c
SRC += \
	orca_spin1.c \
	orca_spin2.c \
	orca_spin3.c \
	orca_spin4.c \
	orca_spin5.c \
	orca_spin6.c \
	orca_spin7.c \
	orca_spin8.c
endif
