/*
 * Copyright (C) 1996-2026 The Squid Software Foundation and contributors
 *
 * Squid software is distributed under GPLv2+ license and includes
 * contributions from numerous individuals and organizations.
 * Please see the COPYING and CONTRIBUTORS files for details.
 */

#ifndef SQUID_LIB_LDAP_LDAP_H
#define SQUID_LIB_LDAP_LDAP_H

#define LDAP_DEPRECATED 1

#if _SQUID_WINDOWS_ && !_SQUID_CYGWIN_
#define snprintf _snprintf
#include <windows.h>
#include <winldap.h>
#ifndef LDAPAPI
#define LDAPAPI __cdecl
#endif /* LDAPAPI */
#ifdef LDAP_VERSION3
#ifndef LDAP_OPT_X_TLS
#define LDAP_OPT_X_TLS 0x6000
#endif /* LDAP_OPT_X_TLS */
/* Some tricks to allow dynamic bind with ldap_start_tls_s entry point at
 * run time.
 */
#undef ldap_start_tls_s
#if LDAP_UNICODE
#define LDAP_START_TLS_S "ldap_start_tls_sW"
typedef WINLDAPAPI ULONG(LDAPAPI * PFldap_start_tls_s) (IN PLDAP, OUT PULONG, OUT LDAPMessage **, IN PLDAPControlW *, IN PLDAPControlW *);
#else
#define LDAP_START_TLS_S "ldap_start_tls_sA"
typedef WINLDAPAPI ULONG(LDAPAPI * PFldap_start_tls_s) (IN PLDAP, OUT PULONG, OUT LDAPMessage **, IN PLDAPControlA *, IN PLDAPControlA *);
#endif /* LDAP_UNICODE */
PFldap_start_tls_s Win32_ldap_start_tls_s;
#define ldap_start_tls_s(l,s,c) Win32_ldap_start_tls_s(l, nullptr, nullptr,s,c)
#endif /* LDAP_VERSION3 */

#else /* non-Windows */

#if HAVE_LBER_H
#include <lber.h>
#endif /* HAVE_LBER_H */
#if HAVE_LDAP_H
#include <ldap.h>
#endif /* HAVE_LDAP_H */

#ifndef LDAP_SECURITY_ERROR
#define LDAP_SECURITY_ERROR(err) (0x2f <= (err) && (err) <= 0x32) // [47, 50]
#endif /* LDAP_SECURITY_ERROR */

#endif /* _SQUID_WINDOWS_ && !_SQUID_CYGWIN_ */

#ifndef LDAP_NO_ATTRS
#define LDAP_NO_ATTRS "1.1"
#endif /* LDAP_NO_ATTRS */

#ifdef LDAP_API_FEATURE_X_OPENLDAP
#if LDAP_VENDOR_VERSION > 194
#define HAS_URI_SUPPORT 1
#endif /* LDAP_VENDOR_VERSION > 194 */
#endif /* LDAP_API_FEATURE_X_OPENLDAP */

/* Glue and helpers shared by Squid components using libldap. */

namespace Ldap {

/// Returns the error code of the last failed LDAP operation on the session.
int Errno(LDAP * ld);

/// Frees memory allocated by the LDAP library (e.g., ldap_get_dn() results).
void MemFree(char *p);

/// Sets when aliases are dereferenced during searches (LDAP_DEREF_*).
void SetAliasDeref(LDAP * ld, int deref);

/// Enables or disables pursuit of LDAP referrals.
void SetReferrals(LDAP * ld, int referrals);

/// Sets the search time limit in seconds (LDAP_NO_LIMIT for none).
void SetTimeLimit(LDAP * ld, int timeLimit);

/// Sets the connection establishment timeout in seconds.
void SetConnectTimeout(LDAP * ld, int timeout);

} // namespace Ldap

#endif /* SQUID_LIB_LDAP_LDAP_H */
