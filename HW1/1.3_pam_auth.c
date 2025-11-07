#include <stdio.h>
#include <security/pam_appl.h>
#include <security/pam_misc.h>

const struct pam_conv conv = {
    misc_conv,
    NULL
};

int main(int argc, char *argv[]) {
    pam_handle_t *pamh = NULL;
    int retval;
    char user[256];

    printf("Please enter user name ");
    scanf("%s", user);

    retval = pam_start("check_user", user, &conv, &pamh);

    if (retval == PAM_SUCCESS)
        retval = pam_authenticate(pamh, 0);

    if (retval == PAM_SUCCESS)
        printf("Hello World\n");
    else
        printf("Error\n");

    if (pamh) {
        pam_end(pamh, retval);
    }

    return retval == PAM_SUCCESS ? 0 : 1;
}

