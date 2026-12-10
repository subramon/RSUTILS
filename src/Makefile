#!/bin/bash


CC = gcc
INCS=-I../inc/ -I../inc/
INCDIR=../inc/

# Default the repo root so the 'all' target works without sourcing to_source.
RSUTILS_SRC_ROOT ?= $(abspath ..)

# Compiler flags per docs/c-style-guide.md (SEI CERT C).
# _GNU_SOURCE is needed for the POSIX APIs used here (strdup, DT_DIR, mkstemp, ...).
CFLAGS = -std=c17 -D_GNU_SOURCE -fPIC -g -fopenmp \
         -Wall -Wextra -pedantic -Wconversion -Wshadow -Wformat=2 -Wstrict-prototypes
# opt in with: make WERROR=1
ifeq ($(WERROR),1)
CFLAGS += -Werror
endif
# opt in with: make SAN=1  (AddressSanitizer + UndefinedBehaviorSanitizer)
ifeq ($(SAN),1)
CFLAGS += -fsanitize=address,undefined -fno-omit-frame-pointer
endif

MYSO = librsutils.so

all : ${MYSO}  ut_task_cpu_time \
	../lua/csv_meta_t.lua  \
	../lua/csv_spec_t.lua   \
	../lua/qtypes_def.lua  \
	cli_asc_to_bin \

# Guideline checks. `strict` fails on any warning; `sanitize` builds with ASan/UBSan.
strict:
	$(MAKE) WERROR=1 all

sanitize:
	$(MAKE) SAN=1 WERROR=1 all

# Eliminate warnings for some files 
lookup8.o : CFLAGS += -Wno-implicit-fallthrough # not my code :-(
read_csv.o : CFLAGS += -Wno-cast-align # for ARM

.c.o :
	$(CC) -c -o $@ $< $(CFLAGS)  $(INCS)


spooky_hash.o : CFLAGS += -Wno-implicit-fallthrough -Wno-cast-qual

SRCS := addr_as_hex_string.c 
SRCS += almost_eq.c 
SRCS += BL_to_txt.c 
SRCS += bf16tofp32.c
SRCS += bin_search_UI4.c
SRCS += cat_to_buf.c 
SRCS += copy_file.c 
SRCS += csv_meta_aux.c 
SRCS += csv_spec_aux.c 
SRCS += file_cat.c 
SRCS += file_as_str.c 
SRCS += file_exists.c 
SRCS += fp32tobf16.c
SRCS += free_2d_array.c 
SRCS += get_bit_u64.c  
SRCS += get_time_as_timestamp.c 
SRCS += get_time_usec.c 
SRCS += get_file_size.c 
SRCS += gsub.c 
SRCS += html_escape.c 
SRCS += html_unescape.c 
SRCS += is_valid_chars_for_num.c 
# SRCS += is_valid_yaml.c 
SRCS += isfile.c 
SRCS += isfile_in_dir.c 
SRCS += isdir.c 
SRCS += line_finder.c
SRCS += num_lines_safe.c
SRCS += levenshtein.c
SRCS += lookup8.c
SRCS += ls.c
SRCS += mk_dir_file_name.c 
SRCS += mk_file.c 
SRCS += mem_info.c 
SRCS += mk_single_quoted.c
SRCS += mk_temp_copy.c
SRCS += mk_temp_file.c
SRCS += mk_temp_file_name.c
SRCS += multiple.c 
SRCS += num_cols.c
SRCS += num_lines.c
SRCS += q_omp_get_num_procs.c  
SRCS += qtypes.c 
SRCS += queue_helpers.c  
SRCS += rand_file_name.c 
SRCS += rdtsc.c 
SRCS += read_csv.c
SRCS += read_to_eoln.c
SRCS += rmtree.c 
SRCS += rs_mmap.c 
SRCS += rs_strcat.c 
SRCS += run_cmd_capture.c 
SRCS += SC_to_txt.c 
SRCS += send_udp_pkt.c  
SRCS += set_bit_u64.c  
SRCS += sort1.c 
SRCS += split_str.c
SRCS += spooky_hash.c 
SRCS += sql_quote.c 
SRCS += str_as_file.c  
SRCS += stretch.c  
SRCS += strnstr.c  
SRCS += str_between.c  
SRCS += swap_bytes.c  
SRCS += task_cpu_time.c
SRCS += proc_info.c
SRCS += tm2time.c 
SRCS += touch.c 
SRCS += trim.c 
SRCS += txt_to_BL.c 
SRCS += txt_to_SC.c 
SRCS += unique.c
SRCS += url.c
SRCS += I4_to_TM1.c


SRCS += ../src/I1_to_txt.c  
SRCS += ../src/I2_to_txt.c  
SRCS += ../src/I4_to_txt.c 
SRCS += ../src/I8_to_txt.c
SRCS += ../src/F4_to_txt.c
SRCS += ../src/F8_to_txt.c
SRCS += ../src/txt_to_I1.c
SRCS += ../src/txt_to_I2.c
SRCS += ../src/txt_to_I4.c
SRCS += ../src/txt_to_I8.c
SRCS += ../src/txt_to_UI1.c
SRCS += ../src/txt_to_UI2.c
SRCS += ../src/txt_to_UI4.c
SRCS += ../src/txt_to_UI8.c
SRCS += ../src/txt_to_F4.c
SRCS += ../src/txt_to_F8.c

OBJS = $(SRCS:.c=.o)

#----------------------------------


${MYSO} : ${GEN_OBJS} ${OBJS}  
	gcc -shared ${CFLAGS} ${QLDFLAGS} ${INCS} \
		${GEN_OBJS} ${OBJS} -o ${MYSO} -latomic 

ut_task_cpu_time : ut_task_cpu_time.c
	gcc -I../inc/ ut_task_cpu_time.c -o ut_task_cpu_time ${MYSO} -lpthread -lm
clean :
	rm -f _*
	rm -f *.so
	rm -f *.o
	rm -f  ${MYSO}
	rm -f cli_asc_to_bin 
	rm -f cli_hit_endp 


../lua/csv_meta_t.lua : ${RSUTILS_SRC_ROOT}/inc/qtypes.h
	echo " return [[ " > ../lua/csv_meta_t.lua 
	luajit ${RSUTILS_SRC_ROOT}/lua/cli_for_cdef.lua  \
		${RSUTILS_SRC_ROOT}/inc/csv_meta_t.h \
		>> ../lua/csv_meta_t.lua 
	echo " ]] " >> ../lua/csv_meta_t.lua 

../lua/csv_spec_t.lua : ${RSUTILS_SRC_ROOT}/inc/qtypes.h
	echo " return [[ " > ../lua/csv_spec_t.lua 
	luajit ${RSUTILS_SRC_ROOT}/lua/cli_for_cdef.lua  \
		${RSUTILS_SRC_ROOT}/inc/csv_spec_t.h \
		>> ../lua/csv_spec_t.lua 
	echo " ]] " >> ../lua/csv_spec_t.lua 

../lua/qtypes_def.lua : ${RSUTILS_SRC_ROOT}/inc/qtypes.h
	echo " return [[ " > ../lua/qtypes_def.lua 
	luajit ${RSUTILS_SRC_ROOT}/lua/cli_for_cdef.lua  \
		${RSUTILS_SRC_ROOT}/inc/qtypes.h \
		>> ../lua/qtypes_def.lua 
	echo " ]] " >> ../lua/qtypes_def.lua 

ut_pg_get_rslt_set : pg_get_rslt_set.c ut_pg_get_rslt_set.c
	 gcc -o ut_pg_get_rslt_set pg_get_rslt_set.c ut_pg_get_rslt_set.c  \
	   -lpq -I/usr/include/postgresql -I../inc/

cli_asc_to_bin :  cli_asc_to_bin.c
	gcc ${CFLAGS} ${INCS} cli_asc_to_bin.c -o cli_asc_to_bin librsutils.so

# do not use following unless you absolutely need to
# else, it breaks the build from UTILS/build/
hardclean :
	rm -f ${GEN_SRCS} ${GEN_INC_FILES}
	rm -f  \
	../lua/csv_meta.lua  \
	../lua/csv_spec.lua   \
	../lua/qtypes_def.lua  \
	../lua/web_info.lua  \


