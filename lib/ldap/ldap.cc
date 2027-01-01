/*
 * Copyright (C) 1996-2026 The Squid Software Foundation and contributors
 *
 * Squid software is distributed under GPLv2+ license and includes
 * contributions from numerous individuals and organizations.
 * Please see the COPYING and CONTRIBUTORS files for details.
 */

#include "squid.h"
#include "ldap.h"

#include <cstdio>
#include <cstdlib>

/* LDAP libraries with LDAP_API_VERSION above 1823 configure sessions via
 * ldap_*_option() calls; older ones expose LDAP structure fields directly. */
#if defined(LDAP_API_VERSION) && LDAP_API_VERSION > 1823
#define SQUID_LDAP_OPTION_API 1
#else
#define SQUID_LDAP_OPTION_API 0
#endif

namespace Ldap {

int
Errno(LDAP * ld)
{
#if SQUID_LDAP_OPTION_API
    int err = 0;
    ldap_get_option(ld, LDAP_OPT_ERROR_NUMBER, &err);
    return err;
#else
    return ld->ld_errno;
#endif /* SQUID_LDAP_OPTION_API */
}

void
MemFree(char *p)
{
#if SQUID_LDAP_OPTION_API
    ldap_memfree(p);
#else
    free(p);
#endif /* SQUID_LDAP_OPTION_API */
}

void
SetAliasDeref(LDAP * ld, int deref)
{
#if SQUID_LDAP_OPTION_API
    ldap_set_option(ld, LDAP_OPT_DEREF, &deref);
#else
    ld->ld_deref = deref;
#endif /* SQUID_LDAP_OPTION_API */
}

void
SetReferrals(LDAP * ld, int referrals)
{
#if SQUID_LDAP_OPTION_API
    int *value = static_cast<int*>(referrals ? LDAP_OPT_ON : LDAP_OPT_OFF);
    ldap_set_option(ld, LDAP_OPT_REFERRALS, value);
#else
    if (referrals)
        ld->ld_options |= LDAP_OPT_REFERRALS;
    else
        ld->ld_options &= ~LDAP_OPT_REFERRALS;
#endif /* SQUID_LDAP_OPTION_API */
}

void
SetTimeLimit(LDAP * ld, int timeLimit)
{
#if SQUID_LDAP_OPTION_API
    ldap_set_option(ld, LDAP_OPT_TIMELIMIT, &timeLimit);
#else
    ld->ld_timelimit = timeLimit;
#endif /* SQUID_LDAP_OPTION_API */
}

void
SetConnectTimeout(LDAP * ld, int timeout)
{
#if SQUID_LDAP_OPTION_API
#if defined(LDAP_OPT_NETWORK_TIMEOUT)
    struct timeval tv;
    tv.tv_sec = timeout;
    tv.tv_usec = 0;
    ldap_set_option(ld, LDAP_OPT_NETWORK_TIMEOUT, &tv);
#elif defined(LDAP_X_OPT_CONNECT_TIMEOUT)
    timeout *= 1000;
    ldap_set_option(ld, LDAP_X_OPT_CONNECT_TIMEOUT, &timeout);
#endif /* LDAP_OPT_NETWORK_TIMEOUT */
#else
    fprintf(stderr, "Connect timeouts not supported in your LDAP library\n");
#endif /* SQUID_LDAP_OPTION_API */
}

} // namespace Ldap
