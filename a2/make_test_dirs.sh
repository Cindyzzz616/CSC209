#!/bin/bash
# Creates a directory named test_dirs containing small file trees for testing
# print_ftree, ftree_save, and ftree_diff. File sizes and permissions are set
# explicitly so that your output can be compared with the expected output.
#
# Usage: ./make_test_dirs.sh
# Running it again deletes and recreates test_dirs, so don't put anything else
# in test_dirs unless you don't plan to run this script again.

# Creates a file named $1 containing $2 bytes, with permissions $3.
make_file() {
    # head will print to stdout $2 bytes from /dev/zero 
    # /dev/zero just gives 0s.
    # The output is redirected to the file $1.
    head -c "$2" /dev/zero > "$1"
    chmod "$3" "$1"
}

rm -rf test_dirs
mkdir test_dirs
cd test_dirs || exit 1

# A single regular file.
make_file single.txt 42 644

# A flat directory. Files are created out of order, and the capitalized
# names show that strcmp order puts uppercase letters before lowercase.
mkdir flat
make_file flat/zebra.txt 100 644
make_file flat/apple.txt 20 600
make_file flat/Makefile 300 640
make_file flat/README 5 444
chmod 755 flat

# Nested directories, an empty directory, symbolic links, a hard link,
# and a hidden file (not included in the tree).
mkdir nested
mkdir nested/src nested/src/lib nested/empty
make_file nested/notes.txt 64 644
make_file nested/.hidden 999 644
make_file nested/src/main.c 512 644
make_file nested/src/lib/util.c 256 644
make_file nested/src/lib/util.h 32 644
ln nested/src/main.c nested/main_hardlink.c
ln -s src/main.c nested/main_link
ln -s .. nested/src/lib/up
chmod 700 nested/empty
chmod 750 nested/src/lib
chmod 755 nested/src nested

# Two versions of the same project, for ftree_diff.
mkdir before
mkdir before/docs before/old_dir before/src
make_file before/README 100 644
make_file before/build.sh 50 644
make_file before/config 10 644
make_file before/docs/guide.txt 400 644
make_file before/old_dir/a.txt 1 644
make_file before/src/main.c 200 644
make_file before/src/util.c 150 644
ln -s src/main.c before/current
chmod 755 before/docs before/old_dir before/src before

mkdir after
mkdir after/docs after/new_dir after/src after/config
make_file after/README 100 644              # unchanged
make_file after/build.sh 50 755             # permissions changed
make_file after/docs/guide.txt 450 644      # size changed
make_file after/new_dir/b.txt 1 644         # new directory
make_file after/src/main.c 200 644          # unchanged
make_file after/src/parse.c 80 644          # new file
make_file after/src/util.c 150 600          # permissions changed
ln -s src/parse.c after/current             # link target changed
chmod 755 after/docs after/new_dir after/src after/config after
                                            # config: file became a directory
                                            # old_dir: removed
