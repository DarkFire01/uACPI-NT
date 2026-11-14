/*
 * PROJECT:     uACPI-NT
 * LICENSE:     MIT (https://spdx.org/licenses/MIT)
 * PURPOSE:     Base header for the NT shim header set
 */

#ifndef _UACPI_NT_NTSHIM_H
#define _UACPI_NT_NTSHIM_H

#if !defined(_NTIFS_) && !defined(_NTDDK_) && !defined(_WDMDDK_)
#include <ntddk.h>
#endif

#ifndef NTDDI_VERSION
#error "NTDDI_VERSION must be defined before including the NT shim headers"
#endif

#ifndef CODE_SEG
#if defined(_MSC_VER)
#define CODE_SEG(segment) __declspec(code_seg(segment))
#elif defined(__GNUC__) || defined(__clang__)
#define CODE_SEG(segment) __attribute__((section(segment)))
#else
#define CODE_SEG(segment)
#endif
#endif

#ifndef INIT_FUNCTION
#define INIT_FUNCTION CODE_SEG("INIT")
#endif

#ifndef PAGED_CODE_SEG
#define PAGED_CODE_SEG CODE_SEG("PAGE")
#endif

#ifndef NTSYSAPI
#define NTSYSAPI DECLSPEC_IMPORT
#endif


struct _LOADER_PARAMETER_BLOCK;
struct _KPRCB;
struct _KPROCESSOR_STATE;

#ifndef _KINTERRUPT_ROUTINE_DEFINED
#define _KINTERRUPT_ROUTINE_DEFINED
typedef VOID (NTAPI *PKINTERRUPT_ROUTINE)(VOID);
#endif

#ifndef PCI_INT_ROUTE_INTRF_STANDARD_VER
#define PCI_INT_ROUTE_INTRF_STANDARD_VER 1

typedef struct _ROUTING_TOKEN
{
    PVOID LinkNode;
    ULONG StaticVector;
    UCHAR Flags;
} ROUTING_TOKEN, *PROUTING_TOKEN;

typedef NTSTATUS
(NTAPI *PGET_INTERRUPT_ROUTING)(
    _In_ PDEVICE_OBJECT Pdo,
    _Out_ ULONG *Bus,
    _Out_ ULONG *PciSlot,
    _Out_ UCHAR *InterruptLine,
    _Out_ UCHAR *InterruptPin,
    _Out_ UCHAR *ClassCode,
    _Out_ UCHAR *SubClassCode,
    _Out_ PDEVICE_OBJECT *ParentPdo,
    _Out_ ROUTING_TOKEN *RoutingToken,
    _Out_ UCHAR *Flags);

typedef NTSTATUS
(NTAPI *PSET_INTERRUPT_ROUTING_TOKEN)(
    _In_ PDEVICE_OBJECT Pdo,
    _In_ PROUTING_TOKEN RoutingToken);

typedef VOID
(NTAPI *PUPDATE_INTERRUPT_LINE)(
    _In_ PDEVICE_OBJECT Pdo,
    _In_ UCHAR LineRegister);

typedef struct _INT_ROUTE_INTERFACE_STANDARD
{
    USHORT Size;
    USHORT Version;
    PVOID Context;
    PINTERFACE_REFERENCE InterfaceReference;
    PINTERFACE_DEREFERENCE InterfaceDereference;
    PGET_INTERRUPT_ROUTING GetInterruptRouting;
    PSET_INTERRUPT_ROUTING_TOKEN SetInterruptRoutingToken;
    PUPDATE_INTERRUPT_LINE UpdateInterruptLine;
} INT_ROUTE_INTERFACE_STANDARD, *PINT_ROUTE_INTERFACE_STANDARD;
#endif

#endif /* _UACPI_NT_NTSHIM_H */
