// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > bsafe_hwchooser.c */
/* INSDNAS.BIN, File 2's DNAS installer: RSA's RCOM 1.1.0 crypto library (its BSAFE part), the hardware chooser. A
   chooser is the list of versions (implementations) of each algorithm a caller allows; a hardware chooser is such a
   list in which an add-on device (a chip that does the sums faster) puts its own versions in place of the software
   ones. The console has no such device, so the game never fills one. The DNAS check (Sony's disc and network check,
   run before File 2 goes online) uses this library to scramble, unscramble and check its data; the player sees only
   the check's progress. Names are RSA's, from the RCOM 1.1.0 source in open-bn (the published source of Sony's BB
   Navigator). Words such as function table and record are explained in libraries/README.md. A hardware list: the
   caller's entries, each device entry followed by the device's own version; then the software list; then a closing
   entry (marked AM_FAUX_AIT) that leads to the device; then an end mark (0). A table of marks kept with the list
   says, for each place, whether the device put that version in (1).
   Built into the game: InstallNewAM, SetDeviceName and B_GetDevice. The others are not (each says why).
   Games: File 2 only.
   Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/bsafe_hwchooser.c
/* This overlay's C already defines these under their address names. */
#define B_InfoCacheAddInfo func_006BC940


#include "rcom/bsafe.h"
#include "rcom/bsafe_amtype.h"

/* The hardware algorithm method that a template entry describes. */
typedef struct BsafeAmMeth {
	B_AlgorithmInfoType *id;        /* 0x00: the algorithm info type of the new entry */
	int (*getLen)(unsigned int *);  /* 0x04: size of the method table to copy */
} BsafeAmMeth;

typedef struct BsafeAmDesc {
	void *buf;          /* 0x00: the method table to copy */
	BsafeAmMeth *meth;  /* 0x04 */
} BsafeAmDesc;

/* An entry of a hardware chooser: an algorithm method and its device. In a template entry
 * am.algorithmInfoType is the chooser object and am.alga a BsafeAmDesc; the entry with
 * AM_FAUX_AIT closes the entries of the chooser and points to the device. */
typedef struct HwAlgorithmMethod {
	B_AlgorithmMethod am;  /* 0x00 */
	union {
		struct HwDevice *device;           /* in the AM_FAUX_AIT entry */
		struct HwAlgorithmMethod *faux;    /* in an entry it installed: the AM_FAUX_AIT entry */
	} link;                /* 0x10 */
	int unk_14;            /* 0x14 */
} HwAlgorithmMethod; /* size = 0x18 */

/* The device of a hardware chooser, allocated with the chooser array. */
typedef struct HwDevice {
	BsafeMemoryPool pool;          /* 0x00: holds the array and the new entries */
	HwAlgorithmMethod **chooser;   /* 0x0C */
	int *addedFlags;               /* 0x10: one per entry, 1 = installed by the device */
	ITEM name;                     /* 0x14 */
	struct HwChooserObj *obj;      /* 0x1C */
	void *handle;                  /* 0x20 */
} HwDevice; /* size = 0x24 */

/* Puts one version into the hardware list being built, after a device entry: the device's own version when it offers
   one, otherwise the matching software version. In: amList, the list being built; index, its full length; outIndex,
   the place to fill; src, the device entry; nextStatus, the device's answer when asked for its versions (0: it has
   them); searchList, the software list; chooserFn, chooserArg and chooserObj, the device's chooser (unused here);
   pAdded, the mark to set when the device's version went in. Out: 0, nextStatus when no software version matches, or
   an error when memory runs out. Runs during the DNAS check only if a hardware chooser is built; the game builds
   none.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int InstallNewAM(amList, index, outIndex, src, nextStatus, searchList, chooserFn, chooserArg, chooserObj, pAdded)
	HwAlgorithmMethod **amList;
	int index;
	int outIndex;
	HwAlgorithmMethod *src;
	int nextStatus;
	HwAlgorithmMethod **searchList;
	int chooserFn;
	int chooserArg;
	int chooserObj;
	int *pAdded;
{
	HwAlgorithmMethod *node;
	unsigned int len;
	HwAlgorithmMethod *parent;
	HwDevice *device;
	BsafeAmMeth *meth;
	B_AlgorithmInfoType *id;
	int status;

	/* The closing entry sits second from the end (the end mark is last); it leads to the device. */
	parent = amList[index - 2];
	meth = ((BsafeAmDesc *)src->am.alga)->meth;
	device = parent->link.device;
	id = meth->id;

	/* The device has no versions: use the software version for the same algorithm, if there is one. */
	if (nextStatus != 0) {
		int i;

		*pAdded = 0;
		if (searchList == 0)
			return nextStatus;
		for (i = 0; searchList[i] != 0; i++) {
			if (searchList[i]->am.algorithmInfoType == id) {
				amList[outIndex] = searchList[i];
				return 0;
			}
		}
		return nextStatus;
	}

	/* The device has one: make a new 24-byte entry like the device entry, with a copy of the device's function
	   table. */
	if ((status = B_MemoryPoolAlloc(&device->pool, (void **)&node, 24)) != 0)
		return status;
	node->am.encryptFlag = src->am.encryptFlag;
	node->unk_14 = src->unk_14;
	node->am.keyInfoType = src->am.keyInfoType;
	node->am.algorithmInfoType = id;
	if ((status = (*meth->getLen)(&len)) != 0)
		return status;
	if ((status = B_MemoryPoolAlloc(&device->pool, &node->am.alga, len)) != 0)
		return status;
	T_memcpy(node->am.alga, ((BsafeAmDesc *)src->am.alga)->buf, len);
	/* Link the new entry to the closing entry, put it in its place and set its mark. */
	node->link.faux = parent;
	amList[outIndex] = node;
	*pAdded = 1;
	return 0;
}

typedef struct HwChooserOps {
	int (*init)(struct HwChooserObj *, int, void *);   /* +0 */
} HwChooserOps;

typedef struct HwChooserObj {
	HwChooserOps *ops;                    /* +0 */
	char pad_04[8];  /* unused, but part of the layout */
	int (*open)(void **, void *);          /* +12 */
	int (*next)(void *, ITEM **);           /* +16 */
	int (*close)(void *);                    /* +20 */
} HwChooserObj;

typedef int (*HwChooserFn)(void **);

/* AM_FAUX_AIT tags the closing entry of an array; the device name "software" is what B_GetDevice
 * returns when no device was chosen; DEVICE_NAME_FLAG is the cache key of the device name. */
extern B_AlgorithmInfoType AM_FAUX_AIT;
extern char bsafe_hwchooser_deviceNameSoftware[];
extern int DEVICE_NAME_FLAG;

/* Fills in the table of marks kept with a new hardware list. Both end places get -1 (the table's end). Then it finds
   the closing entry of the template list and copies that list's marks across, where each 1 is a version the device
   put in. Out: 0.
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
static int PrepareAmEntry(entry, n, templateList, obj)
	HwAlgorithmMethod *entry;
	int n;
	HwAlgorithmMethod **templateList;
	HwChooserObj *obj;
{
	int *flags;
	int *src;
	int i, j, k;

	flags = entry->link.device->addedFlags;
	/* Mark the table's last two places with -1, its end mark. */
	flags[n - 2] = -1;
	flags[n - 1] = -1;
	/* Find the template's closing entry; without one there are no marks to copy. */
	for (i = 0; ; i++) {
		HwAlgorithmMethod *e = templateList[i];
		if (e == 0)
			return 0;
		if (e->am.algorithmInfoType == &AM_FAUX_AIT)
			goto found;
	}
found:
	/* Copy the template's marks across, one per entry, up to its -1 end mark. */
	src = templateList[i]->link.device->addedFlags;
	j = 0;
	k = 0;
	while (src[j] != -1) {
		if (src[j] == 1)
			flags[k] = src[j];
		j++;
		templateList++;
		k++;
		/* After each device entry the new list has one extra place (the device's version), so skip one more mark. */
		if ((*templateList)->am.algorithmInfoType == (B_AlgorithmInfoType *)obj)
			k++;
	}
	return 0;
}

/* Takes the memory for a hardware list: a 36-byte device record, one block holding the closing entry (24 bytes) and
   the table of marks, and the list itself (n places of 4 bytes, all set to 0xFF until filled). It then puts the
   closing entry second from the end and the end mark (0) last. In: where to put the list, n (its places), the
   device, its open handle and its name. Out: 0, or BE_ALLOC when memory runs out.
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
static int BuildAmArray(pOut, n, obj, handle, deviceName)
	HwAlgorithmMethod ***pOut;
	int n;
	HwChooserObj *obj;
	void *handle;
	ITEM *deviceName;
{
	HwDevice *device;
	char *mem;
	HwAlgorithmMethod *ent;
	unsigned int size;

	/* The device record (36 bytes), cleared, with its own memory pool. */
	device = T_malloc(36);
	if (device == 0)
		return BE_ALLOC;
	T_memset(device, 0, 36);
	B_MemoryPoolConstructor(&device->pool);
	size = n * 4;
	/* One block for the closing entry and the marks: n marks of 4 bytes, plus 32 bytes for the 24-byte entry and
	   lining up. */
	mem = T_malloc(size + 32);
	if (mem == 0) {
		T_free(device);
		return BE_ALLOC;
	}
	T_memset(mem, 0, size + 32);
	ent = (HwAlgorithmMethod *)mem;
	/* The marks start after the entry, moved up to the next multiple of 8 bytes (always at least 1 byte on). */
	mem += 24;
	mem += 8 - ((unsigned int)mem & 7);
	/* The closing entry: marked AM_FAUX_AIT, leading to the device, which keeps the open handle, the chooser and its
	   name. */
	ent->link.device = device;
	ent->am.algorithmInfoType = &AM_FAUX_AIT;
	ent->unk_14 = 0;
	device->handle = handle;
	device->obj = obj;
	device->addedFlags = (int *)mem;
	if (deviceName != 0) {
		device->name.data = deviceName->data;
		device->name.len = deviceName->len;
	}
	/* The list itself, owned by the device's pool; every byte 0xFF (255) until it is filled. */
	if (B_MemoryPoolAlloc(&device->pool, (void **)pOut, size) != 0) {
		T_free(ent->link.device);
		T_free(ent);
		return BE_ALLOC;
	}
	T_memset(*pOut, 255, size);
	device->chooser = *pOut;
	(*pOut)[n - 2] = ent;
	(*pOut)[n - 1] = 0;
	return 0;
}

/* Counts how many places a hardware list needs. It walks the template list up to its closing entry and counts the
   device entries. Out: 0 when there are none (the device has nothing to add), and also 0 when the software list
   already ends with a closing entry (it is itself a hardware list, which cannot be nested). Otherwise: the
   template's entries, plus one place for each device version, plus 2 (the closing entry and the end mark); *pCount
   gets the number of software entries.
   Not built into the game: INSDNAS uses its own copy, func_006C3280, in hwchooser_f2.c.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
static int CountAmList(templateList, softwareList, obj, pCount)
	HwAlgorithmMethod **templateList;
	HwAlgorithmMethod **softwareList;
	HwChooserObj *obj;
	int *pCount;
{
	int n;
	int i;
	HwAlgorithmMethod *e;

	i = 0;
	n = 0;
	/* Count the device entries (n) and the template's entries before its closing entry (i). */
	while ((e = templateList[i]) != 0) {
		if (e->am.algorithmInfoType == (B_AlgorithmInfoType *)obj)
			n++;
		if (e->am.algorithmInfoType == &AM_FAUX_AIT)
			break;
		i++;
	}
	if (n == 0)
		return 0;
	/* Places: template entries + device versions + the closing entry and the end mark. */
	n += i + 2;

	i = 0;
	/* Count the software entries; a software list that ends with a closing entry gives 0. */
	if (softwareList != 0) {
		while (softwareList[i] != 0)
			i++;
		e = softwareList[i - 1];
		if (e->am.algorithmInfoType == &AM_FAUX_AIT)
			return 0;
	}
	*pCount = i;
	return n;
}

/* Builds a hardware list (a chooser in which a device's own versions stand next to the software ones). In: the
   template list (the caller's entries, device entries among them), where to put the new list (it must be empty), the
   software list, the function that hands back the device, and a value for the device. Out: 0, BE_INPUT_DATA when
   there is no place for the list or it is not empty, BE_ALG_OPERATION_UNKNOWN when the device function does not
   answer 2 (its "I am a device" answer), BE_METHOD_NOT_IN_CHOOSER when there is nothing to add, or the device's or
   memory's error.
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.

   Step map: 1 get the device; 2 start it, open it and ask its name and versions; 3 count the places needed (close
   the device and stop on any error); 4 take the memory; 5 copy the marks; 6 copy the template's entries, putting
   each device version after its device entry; 7 add the software entries; on an error, free it all.

   Games: File 2 only.
   Versions: Japanese. */
int B_CreateHardwareChooser(templateList, pOut, softwareList, chooser, chooserArg)
	HwAlgorithmMethod **templateList;
	HwAlgorithmMethod ***pOut;
	HwAlgorithmMethod **softwareList;
	HwChooserFn chooser;
	void *chooserArg;
{
	HwChooserObj *obj;
	void *handle;
	ITEM *deviceName;
	int softwareCount;
	int templateSlots;
	int nextStatus;
	int status;
	int i, j;
	HwAlgorithmMethod *entry;
	HwAlgorithmMethod *e;
	int *flags;

	templateSlots = 0;
	nextStatus = 0;
	softwareCount = 0;
	handle = 0;
	obj = 0;
	deviceName = 0;
	/* Check the place for the list: it must exist and be empty. */
	if (pOut == 0)
		return BE_INPUT_DATA;
	if (*pOut != 0)
		return BE_INPUT_DATA;
	/* Step 1: the device function must answer 2 and hand back the device. */
	if ((*chooser)((void **)&obj) != 2)
		return BE_ALG_OPERATION_UNKNOWN;

	do {
		/* Step 2: start the device, then open it. */
		status = (*obj->ops->init)(obj, 0, chooserArg);
		if (status != 0)
			break;
		status = (*obj->open)(&handle, chooserArg);
		if (status != 0)
			break;
		/* Ask the device for its name and versions; a hardware fault stops here, any other answer is kept for
		   InstallNewAM. */
		nextStatus = (*obj->next)(handle, &deviceName);
		if (nextStatus != 0) {
			status = nextStatus;
			if (status != BE_HARDWARE)
				goto opened;
		}
		status = BE_METHOD_NOT_IN_CHOOSER;
		/* Step 3: count the places; nothing to add is an error. */
		templateSlots = CountAmList(templateList, softwareList, obj, &softwareCount);
		if (templateSlots != 0)
			status = 0;
	} while (0);
opened:
	/* Any error so far: close the device and stop. */
	if (status != 0) {
		(*obj->close)(handle);
		return status;
	}

	do {
		/* Step 4: take the memory for the list. */
		status = BuildAmArray(pOut, templateSlots + softwareCount, obj, handle, deviceName);
		if (status != 0)
			break;
		entry = (*pOut)[templateSlots + softwareCount - 2];
		/* Step 5: fill in the table of marks. */
		status = PrepareAmEntry(entry, templateSlots + softwareCount, templateList, obj);
		if (status != 0)
			goto destroy;
		j = 0;
		flags = entry->link.device->addedFlags;
		/* Step 6: copy the template's entries; after each device entry, put in the device's version (or the software
		   one). */
		for (i = 0; templateList[i] != 0 && (e = templateList[i])->am.algorithmInfoType != &AM_FAUX_AIT; i++) {
			(*pOut)[j] = templateList[i];
			j++;
			if (e->am.algorithmInfoType == (B_AlgorithmInfoType *)obj) {
				status = InstallNewAM(*pOut, templateSlots + softwareCount, j,
						      e, nextStatus, softwareList, chooser,
						      chooserArg, obj,
						      &flags[j]);
				if (status != 0)
					break;
				j++;
			}
		}
		if (status == 0) {
			/* Step 7: add the software entries at the end. */
			for (i = 0; i < softwareCount; i++, j++)
				(*pOut)[j] = softwareList[i];
		}
	} while (0);
	if (status == 0)
		return 0;
/* On an error after the memory was taken: free the list and leave the caller's place empty. */
destroy:
	B_DestroyHardwareChooser(pOut);
	*pOut = 0;
	return status;
}

/* Frees a hardware list: finds its last entry; when that is the closing entry, frees the device's pool, closes the
   device, and frees the device record and the closing entry's block. A list whose last entry is not a closing entry
   (an ordinary chooser) is left alone and nothing is freed.
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
void B_DestroyHardwareChooser(HwAlgorithmMethod ***pObj)
{
    HwAlgorithmMethod **obj = *pObj;
    if (obj != 0) {
        unsigned int idx = 0;
        HwAlgorithmMethod **p = obj;
        HwAlgorithmMethod *entry = *p;
        if (entry != 0) {
            /* Walk to the end mark (0), counting the entries. */
            do {
                p++;
                idx++;
            } while (*p != 0);
        }
        {
            /* Only a list that ends with a closing entry is a hardware list to free. */
            entry = obj[idx - 1];
            if (entry->am.algorithmInfoType == &AM_FAUX_AIT) {
                HwDevice *device = entry->link.device;
                HwChooserObj *chooserObj = device->obj;
                int (*fn)(void *);
                B_MemoryPoolDestructor(&device->pool);
                fn = chooserObj->close;
                fn(device->handle);
                T_free(entry->link.device);
                T_free(entry);
                *pObj = 0;
            }
        }
    }
}

/* After a version has been picked for an algorithm record, notes the name of the device that supplied it, if a
   device did. In: the record, the algorithm's descriptor, its direction (scramble or unscramble), its function
   table, and the chooser list. Out: 0, or an error when memory runs out. Runs during the DNAS check, when a
   scrambler starts; with the game's ordinary lists it finds no device and notes nothing.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int SetDeviceName(BsafeAlgorithmObj *algorithm, B_AlgorithmInfoType *infoType, int encryptFlag, void *alga,
                  HwAlgorithmMethod **array)
{
    int found = -1;
    unsigned int i;
    int *flags;
    HwDevice *device;

    /* Find the picked version's place in the list, and the closing entry; a list without one is not a hardware list. */
    for (i = 0; ; i++) {
        if (array[i] == 0)
            return 0;
        if (found == -1 && array[i]->am.algorithmInfoType == infoType && array[i]->am.encryptFlag == encryptFlag
                && array[i]->am.alga == alga)
            found = i;
        if (array[i]->am.algorithmInfoType == &AM_FAUX_AIT)
            break;
    }
    if (found == -1)
        return 0;

    /* Look up that place's mark: 0, the version is software. */
    flags = array[i]->link.device->addedFlags;
    if (flags[found] == 0)
        return 0;

    /* The device put it in: note its name in the record's settings. */
    device = array[found]->link.faux->link.device;
    return B_InfoCacheAddInfo(&algorithm->cache, &DEVICE_NAME_FLAG, &device->name);
}

/* Gives the name of the device an algorithm record is using: "software" (9 bytes with the closing zero) when it uses
   none. Out: 0. Runs during the DNAS check when a caller asks which device a scrambler uses.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int B_GetDevice(ITEM *outInfo, BsafeInfoCache *cache)
{
    ITEM *found;
    int status;
    outInfo->data = (unsigned char *)bsafe_hwchooser_deviceNameSoftware;
    outInfo->len = 9;
    status = B_InfoCacheFindInfo(cache, &found, &DEVICE_NAME_FLAG);
    if (status != 0)
        return 0;
    outInfo->data = found->data;
    outInfo->len = found->len;
    return 0;
}
