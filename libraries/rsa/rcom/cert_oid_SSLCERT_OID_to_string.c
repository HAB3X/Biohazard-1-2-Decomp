// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > cert_oid_SSLCERT_OID_to_string.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (cert_oid.c).
   SSLCERT_OID_to_string: the long or short attribute name of a 2.5.4.x object identifier, or null.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* Turns the 3-byte packed label of a name part into its usual name, long ("commonName") or short ("CN"). The label
   must start 0x55, 4 (the standard "2.5.4" family of name parts); the third byte picks the part. Out: the name, or 0
   for a label it does not know.
   Name: RCOM's own name, from its published source (cert_oid.c of RCOM 1.1.0). The online security code uses it to
   name the parts of a certificate's names.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/cert_oid.c SSLCERT_OID_to_string
const char *SSLCERT_OID_to_string(oid, len, shortform) const unsigned char *oid;
long len;
int shortform;
{
    if (len != 3) {
        return 0;
    }

    if (oid[0] != 0x55 || oid[1] != 4) {
        return 0;
    }

    switch (oid[2]) {
    case 3:
        return shortform == 0 ? "commonName" : "CN";
    case 4:
        return shortform == 0 ? "surname" : "S";
    case 5:
        return shortform == 0 ? "serialNumber" : "SN";
    case 6:
        return shortform == 0 ? "countryName" : "C";
    case 7:
        return shortform == 0 ? "localityName" : "L";
    case 8:
        return shortform == 0 ? "stateOrProvinceName" : "ST";
    case 10:
        return shortform == 0 ? "organizationName" : "O";
    case 11:
        return shortform == 0 ? "organizationalUnitName" : "OU";
    case 12:
        return shortform == 0 ? "title" : "T";
    case 13:
        return shortform == 0 ? "description" : "D";
    case 42:
        return shortform == 0 ? "givenName" : "G";
    case 43:
        return shortform == 0 ? "initials" : "I";
    case 45:
        return shortform == 0 ? "uniqueIdentifier" : "UID";
    default:
        break;
    }

    return 0;
}
