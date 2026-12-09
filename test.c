// Just experimenting with colors

#include <stdio.h>

int main()
{
  printf(
    "Color testing:\n\n"

    "\033[30mBlack\033[0m\n"
    "\033[31mRed\033[0m\n"
    "\033[32mGreen\033[0m\n"
    "\033[33mYellow\033[0m\n"
    "\033[34mBlue\033[0m\n"
    "\033[35mMagenta\033[0m\n"
    "\033[36mCyan\033[0m\n"
    "\033[37mWhite\033[0m\n"

    "\nOther colors:\n\n"

    "\033[91mBright Red\033[0m\n"
    "\033[92mBright Green\033[0m\n"
    "\033[93mBright Yellow\033[0m\n"
    "\033[94mBright Blue\033[0m\n"
    "\033[95mBright Magenta\033[0m\n"
    "\033[96mBright Cyan\033[0m\n"
  );
}

/*
Replace 3 with 9 for bright text, and 4 with 10 for bright backgrounds:
• Bright Red text: \033[91m
• Bright Green text: \033[92m
• Bright Yellow text: \033[93m
• Bright Blue text: \033[94m
• Bright Magenta text: \033[95m
• Bright Cyan text: \033[96m

Text Styles & Custom RGB

• Bold: \033[1m (combine with color using semicolons, like \033[1;31m for bold red)
• Underline: \033[4m
• 24-bit Custom RGB: \033[38;2;<R>;<G>;<B>m (for example, \033[38;2;255;165;0m prints orange)
*/