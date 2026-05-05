# -*- mode: sh-mode; -*-
# created 2017-02-01 01:24
#if="$HOME/djvu.djvu" # file path
# djvulen=$(djvused -e 'n' "$if")
# # somehow get the title and id of each page?
# for (( i=0; i<=$djvulen ))
# for (( i=102; i<=384; i++ ))
# do
#  djvused ~/djvu.djvu -e "select $i; set-page-title __sk_0$((i-2)).djvu; save"
# done

# djvused ls format:
#  NUMBER  P  SIZE  ID  TITLE
#djvused_ls_entire_output=$(djvused "$if" -e "ls")
# vars=( $var)
# echo "third word of var: '${vars[8]}'"

#mapfile -t djvused_ls_line <<< "$djvused_ls_entire_output"
# djvused_ls_bits=( ${djvused_ls_line[0]} )
# echo "${djvused_ls_bits[3]}"
# echo "${#djvused_ls_line[@]}" # length of the array
# for l in "${!djvused_ls_line[@]}"; do
#     djvused_ls_bits=( ${djvused_ls_line[$l]} )
#     pageid=${djvused_ls_bits[3]}
#     djvused "$if" -e "select $l; set-page-title $pageid; save"
# done

# function djtitlecleanup()
# {
printf "  djvu file to clean up (back it up first!): 
  > "
read filepath
# expand possible tildes in path
filepath=${filepath/#\~/$HOME}
echo "$filepath"
if [ -f "$filepath" ]; then
    echo "this will take some time"
    # TODO: print estimated how long based on number of pages

    # djvused ls format:
    #  NUMBER  P  SIZE  ID  TITLE
    djvused_ls_entire_output=$(djvused "$filepath" -e "ls")
    # split output into lines
    mapfile -t djvused_ls_line <<< "$djvused_ls_entire_output"
    for l in "${!djvused_ls_line[@]}"; do
        djvused_ls_bits=( ${djvused_ls_line[$l]} )
        if [ $l == 0 ]; then
            echo "${djvused_ls_line[$l]}"
            echo "${djvused_ls_bits[1]} - ${djvused_ls_bits[4]}" # why does this not work?
        fi
        if [ $l == 0 ]; then
            echo "please?"
        fi
        # TODO: check return values here and catch errors
        # if there already isn’t a title, nothing to do
        if [ "${djvused_ls_bits[4]}" == "" ]; then
            continue
        # check that it is a page (or we will error out)
        elif [ "${djvused_ls_bits[1]}" == "P" ]; then
            echo "${djvused_ls_bits[4]}"
            pageid=${djvused_ls_bits[3]}
            djvused "$filepath" -e "select $l; set-page-title $pageid; save"
            printf "."
        fi
    done
else
    echo "  error: invalid path"
    exit 1
fi
# }
