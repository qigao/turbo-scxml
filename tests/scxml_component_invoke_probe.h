#ifndef SCXML_COMPONENT_INVOKE_PROBE_H
#define SCXML_COMPONENT_INVOKE_PROBE_H

/* Strictly test-only CMeta capability projected from an existing
 * Salts ServiceHost Scope. No public TurboSCXML or Salts ABI additions. */
#include <scxml/provider.h>
#include <cnet/cnet.h>
#include <cmeta/object_interface.h>

#include <stdatomic.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct scxml_test_cnet_observer_stats {
    uint64_t invoke_token;
    int marker;
    size_t native_sends;
    size_t native_send_bytes;
    size_t native_state_callbacks;
    size_t stale_callbacks;
    bool native_connected;
    bool native_terminal;
    bool invoke_closed;
} scxml_test_cnet_observer_stats;

/* Host-owned, address-stable C11 atomic rendezvous. The DSO borrows this
 * test-only gate until the selected CNet owner callback returns. */
typedef struct scxml_test_cnet_callback_gate {
    atomic_int entered;
    atomic_int release;
    atomic_int timed_out;
} scxml_test_cnet_callback_gate;

static const cmeta_type_identity probe_observer_identity = CMETA_TYPE_ID_ATOM_INIT("turboscxml.test.cnet_observer.v1");
static const cmeta_type_desc probe_observer_type = {"cnet_observer", sizeof(cnet_observer), CMETA_ALIGNOF(cnet_observer),
    CMETA_T_OBJECT, NULL, NULL, &probe_observer_identity};
static const cmeta_type_identity probe_observer_ptr_identity = CMETA_TYPE_ID_POINTER_INIT(&probe_observer_identity);
static const cmeta_type_desc probe_observer_ptr = {"cnet_observer *", sizeof(cnet_observer *), CMETA_ALIGNOF(cnet_observer *),
    CMETA_T_POINTER, &probe_observer_type, NULL, &probe_observer_ptr_identity};
static const cmeta_type_identity probe_stats_identity = CMETA_TYPE_ID_ATOM_INIT("turboscxml.test.scxml_test_cnet_observer_stats.v1");
static const cmeta_type_desc probe_stats_type = {"scxml_test_cnet_observer_stats", sizeof(scxml_test_cnet_observer_stats), CMETA_ALIGNOF(scxml_test_cnet_observer_stats),
    CMETA_T_OBJECT, NULL, NULL, &probe_stats_identity};
static const cmeta_type_identity probe_stats_ptr_identity = CMETA_TYPE_ID_POINTER_INIT(&probe_stats_identity);
static const cmeta_type_desc probe_stats_ptr = {"scxml_test_cnet_observer_stats *", sizeof(scxml_test_cnet_observer_stats *), CMETA_ALIGNOF(scxml_test_cnet_observer_stats *),
    CMETA_T_POINTER, &probe_stats_type, NULL, &probe_stats_ptr_identity};
static const cmeta_type_identity probe_gate_identity = CMETA_TYPE_ID_ATOM_INIT("turboscxml.test.scxml_test_cnet_callback_gate.v1");
static const cmeta_type_desc probe_gate_type = {"scxml_test_cnet_callback_gate", sizeof(scxml_test_cnet_callback_gate), CMETA_ALIGNOF(scxml_test_cnet_callback_gate),
    CMETA_T_OBJECT, NULL, NULL, &probe_gate_identity};
static const cmeta_type_identity probe_gate_ptr_identity = CMETA_TYPE_ID_POINTER_INIT(&probe_gate_identity);
static const cmeta_type_desc probe_gate_ptr = {"scxml_test_cnet_callback_gate *", sizeof(scxml_test_cnet_callback_gate *), CMETA_ALIGNOF(scxml_test_cnet_callback_gate *),
    CMETA_T_POINTER, &probe_gate_type, NULL, &probe_gate_ptr_identity};

#define SCXML_TEST_CNET_PROBE_METHODS(X, I) \
    X(I, FR1, bool, get_observer, io, &scxml_abi_bool, CMETA_ABI_SCALAR, CMETA_RESULT_VALUE, \
      (cnet_observer *, out, CMETA_PARAM_OUT | CMETA_PARAM_BORROWED, &probe_observer_ptr, CMETA_ABI_OBJECT_POINTER)) \
    X(I, FR1, bool, snapshot, io, &scxml_abi_bool, CMETA_ABI_SCALAR, CMETA_RESULT_VALUE, \
      (scxml_test_cnet_observer_stats *, out, CMETA_PARAM_OUT | CMETA_PARAM_BORROWED, &probe_stats_ptr, CMETA_ABI_OBJECT_POINTER)) \
    X(I, FR1, bool, arm_send_gate, io, &scxml_abi_bool, CMETA_ABI_SCALAR, CMETA_RESULT_VALUE, \
      (scxml_test_cnet_callback_gate *, gate, CMETA_PARAM_INOUT | CMETA_PARAM_BORROWED, &probe_gate_ptr, CMETA_ABI_OBJECT_POINTER)) \
    X(I, FR1, bool, arm_terminal_gate, io, &scxml_abi_bool, CMETA_ABI_SCALAR, CMETA_RESULT_VALUE, \
      (scxml_test_cnet_callback_gate *, gate, CMETA_PARAM_INOUT | CMETA_PARAM_BORROWED, &probe_gate_ptr, CMETA_ABI_OBJECT_POINTER)) \
    X(I, FR1, bool, arm_cancel_gate, io, &scxml_abi_bool, CMETA_ABI_SCALAR, CMETA_RESULT_VALUE, \
      (scxml_test_cnet_callback_gate *, gate, CMETA_PARAM_INOUT | CMETA_PARAM_BORROWED, &probe_gate_ptr, CMETA_ABI_OBJECT_POINTER))

CMETA_INTERFACE(scxml_test_cnet_probe, SCXML_TEST_CNET_PROBE_METHODS);
CMETA_OBJECT_INTERFACE_ADAPTER(scxml_test_cnet_probe);

#endif /* SCXML_COMPONENT_INVOKE_PROBE_H */
