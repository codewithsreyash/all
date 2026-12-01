#!/bin/bash

while true; do
    echo "=================================="
    echo " FILE PERMISSION & OWNERSHIP MENU"
    echo "=================================="
    echo "1. Check Permissions of a File/Directory"
    echo "2. Check Ownership of a File/Directory"
    echo "3. Set (Change) Permissions - chmod"
    echo "4. Set (Change) Owner - chown"
    echo "5. Set (Change) Group Owner - chgrp"
    echo "6. Check Specific Permission (Read/Write/Execute)"
    echo "7. Exit"

    echo -n "Enter your choice: "
    read choice

    if ! [[ "$choice" =~ ^[0-9]+$ ]]; then
        echo "Error: Please enter a valid numeric choice (1-7)."
        echo
        continue
    fi

    if [ "$choice" -eq 7 ]; then
        echo "Exiting..."
        exit 0
    fi

    if [ "$choice" -ge 1 ] && [ "$choice" -le 6 ]; then
        echo -n "Enter file/directory name (with path if needed): "
        read target

        if [ ! -e "$target" ]; then
            echo "Error: '$target' does not exist. Please check the path and try again."
            echo
            continue
        fi
    fi

    case $choice in
        1)
            echo "Permissions of '$target':"
            ls -ld "$target"
            ;;

        2)
            echo "Ownership of '$target':"
            stat -c "Owner: %U Group: %G" "$target"
            ;;

        3)
            echo -n "Enter permission mode (e.g. 755, 644, u+x, go-w): "
            read mode

            errfile=$(mktemp)
            chmod "$mode" "$target" 2>"$errfile"

            if [ $? -eq 0 ]; then
                echo "Permissions updated successfully."
                ls -ld "$target"
            else
                echo "Error: Failed to change permissions."
                cat "$errfile"
            fi

            rm -f "$errfile"
            ;;

        4)
            echo -n "Enter new owner username: "
            read newowner

            errfile=$(mktemp)
            chown "$newowner" "$target" 2>"$errfile"

            if [ $? -eq 0 ]; then
                echo "Owner updated successfully."
                stat -c "Owner: %U Group: %G" "$target"
            else
                echo "Error: Failed to change owner (root privileges may be required - run the script with sudo)."
                cat "$errfile"
            fi

            rm -f "$errfile"
            ;;

        5)
            echo -n "Enter new group name: "
            read newgroup

            errfile=$(mktemp)
            chgrp "$newgroup" "$target" 2>"$errfile"

            if [ $? -eq 0 ]; then
                echo "Group owner updated successfully."
                stat -c "Owner: %U Group: %G" "$target"
            else
                echo "Error: Failed to change group (root privileges may be required - run the script with sudo)."
                cat "$errfile"
            fi

            rm -f "$errfile"
            ;;

        6)
            echo "Checking specific permissions for '$target':"

            if [ -r "$target" ]; then
                echo " Read permission : YES"
            else
                echo " Read permission : NO"
            fi

            if [ -w "$target" ]; then
                echo " Write permission : YES"
            else
                echo " Write permission : NO"
            fi

            if [ -x "$target" ]; then
                echo " Execute permission : YES"
            else
                echo " Execute permission : NO"
            fi
            ;;

        *)
            echo "Invalid choice! Please select an option between 1 and 7."
            ;;
    esac

    echo
done
