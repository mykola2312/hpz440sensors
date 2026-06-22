#include <sys/param.h>
#include <sys/kernel.h>
#include <sys/module.h>
#include <sys/systm.h>
#include <sys/errno.h>
#include <sys/sysctl.h>

#include <contrib/dev/acpica/include/acpi.h>

static int
hpz440_read_value(int idx, int *out)
{
    ACPI_STATUS status;
    ACPI_OBJECT arg;
    ACPI_OBJECT_LIST args;
    ACPI_BUFFER ret;
    ACPI_OBJECT *obj;
    ACPI_OBJECT *elems;

    *out = 0;

    memset(&arg, 0, sizeof(arg));
    arg.Type = ACPI_TYPE_INTEGER;
    arg.Integer.Value = idx;

    args.Count = 1;
    args.Pointer = &arg;

    ret.Length = ACPI_ALLOCATE_BUFFER;
    ret.Pointer = NULL;

    status = AcpiEvaluateObject(NULL, "\\_SB.WMIS.WQAE", &args, &ret);
    if (ACPI_FAILURE(status)) {
        printf("hpz440sensors: WQAE(%d) failed: %s\n",
            idx, AcpiFormatException(status));
        return (EIO);
    }

    obj = (ACPI_OBJECT *)ret.Pointer;
    if (obj == NULL)
        return (ENXIO);

    if (obj->Type != ACPI_TYPE_PACKAGE) {
        AcpiOsFree(ret.Pointer);
        return (ENXIO);
    }

    if (obj->Package.Count < 14) {
        AcpiOsFree(ret.Pointer);
        return (ENXIO);
    }

    elems = obj->Package.Elements;

    if (elems[13].Type != ACPI_TYPE_INTEGER) {
        AcpiOsFree(ret.Pointer);
        return (ENXIO);
    }

    *out = (int)elems[13].Integer.Value;

    AcpiOsFree(ret.Pointer);
    return (0);
}

static int
hpz440_sysctl_sensor(SYSCTL_HANDLER_ARGS)
{
    int value;
    int error;

    error = hpz440_read_value((int)arg2, &value);
    if (error != 0)
        return (error);

    return (sysctl_handle_int(oidp, &value, 0, req));
}

SYSCTL_NODE(_hw, OID_AUTO, hpz440, CTLFLAG_RD | CTLFLAG_MPSAFE, 0,
    "HP Z440 ACPI/WMI sensors");

SYSCTL_NODE(_hw_hpz440, OID_AUTO, fan, CTLFLAG_RD | CTLFLAG_MPSAFE, 0,
    "HP Z440 fan sensors");

SYSCTL_NODE(_hw_hpz440, OID_AUTO, temp, CTLFLAG_RD | CTLFLAG_MPSAFE, 0,
    "HP Z440 temperature sensors");

SYSCTL_PROC(_hw_hpz440_fan, OID_AUTO, cpu0_rpm,
    CTLTYPE_INT | CTLFLAG_RD | CTLFLAG_MPSAFE,
    0, 0, hpz440_sysctl_sensor, "I", "CPU0 Fan RPM");

SYSCTL_PROC(_hw_hpz440_fan, OID_AUTO, cpu1_rpm,
    CTLTYPE_INT | CTLFLAG_RD | CTLFLAG_MPSAFE,
    0, 1, hpz440_sysctl_sensor, "I", "CPU1 Fan RPM");

SYSCTL_PROC(_hw_hpz440_fan, OID_AUTO, rear_chassis0_rpm,
    CTLTYPE_INT | CTLFLAG_RD | CTLFLAG_MPSAFE,
    0, 2, hpz440_sysctl_sensor, "I", "Rear Chassis Fan0 RPM");

SYSCTL_PROC(_hw_hpz440_fan, OID_AUTO, rear_chassis1_rpm,
    CTLTYPE_INT | CTLFLAG_RD | CTLFLAG_MPSAFE,
    0, 3, hpz440_sysctl_sensor, "I", "Rear Chassis Fan1 RPM");

SYSCTL_PROC(_hw_hpz440_fan, OID_AUTO, front_chassis0_rpm,
    CTLTYPE_INT | CTLFLAG_RD | CTLFLAG_MPSAFE,
    0, 4, hpz440_sysctl_sensor, "I", "Front Chassis Fan0 RPM");

SYSCTL_PROC(_hw_hpz440_fan, OID_AUTO, front_chassis1_rpm,
    CTLTYPE_INT | CTLFLAG_RD | CTLFLAG_MPSAFE,
    0, 5, hpz440_sysctl_sensor, "I", "Front Chassis Fan1 RPM");

SYSCTL_PROC(_hw_hpz440_fan, OID_AUTO, memory0_rpm,
    CTLTYPE_INT | CTLFLAG_RD | CTLFLAG_MPSAFE,
    0, 6, hpz440_sysctl_sensor, "I", "Memory Fan0 RPM");

SYSCTL_PROC(_hw_hpz440_fan, OID_AUTO, memory1_rpm,
    CTLTYPE_INT | CTLFLAG_RD | CTLFLAG_MPSAFE,
    0, 7, hpz440_sysctl_sensor, "I", "Memory Fan1 RPM");

SYSCTL_PROC(_hw_hpz440_fan, OID_AUTO, memory2_rpm,
    CTLTYPE_INT | CTLFLAG_RD | CTLFLAG_MPSAFE,
    0, 8, hpz440_sysctl_sensor, "I", "Memory Fan2 RPM");

SYSCTL_PROC(_hw_hpz440_fan, OID_AUTO, memory3_rpm,
    CTLTYPE_INT | CTLFLAG_RD | CTLFLAG_MPSAFE,
    0, 9, hpz440_sysctl_sensor, "I", "Memory Fan3 RPM");

SYSCTL_PROC(_hw_hpz440_fan, OID_AUTO, aux_rpm,
    CTLTYPE_INT | CTLFLAG_RD | CTLFLAG_MPSAFE,
    0, 10, hpz440_sysctl_sensor, "I", "Aux Fan RPM");

SYSCTL_PROC(_hw_hpz440_fan, OID_AUTO, cpu0_lc_rpm,
    CTLTYPE_INT | CTLFLAG_RD | CTLFLAG_MPSAFE,
    0, 11, hpz440_sysctl_sensor, "I", "CPU0 LC Fan RPM");

SYSCTL_PROC(_hw_hpz440_fan, OID_AUTO, cpu1_lc_rpm,
    CTLTYPE_INT | CTLFLAG_RD | CTLFLAG_MPSAFE,
    0, 12, hpz440_sysctl_sensor, "I", "CPU1 LC Fan RPM");

SYSCTL_PROC(_hw_hpz440_temp, OID_AUTO, cpu0_celsius,
    CTLTYPE_INT | CTLFLAG_RD | CTLFLAG_MPSAFE,
    0, 13, hpz440_sysctl_sensor, "I", "CPU0 Temperature Celsius");

SYSCTL_PROC(_hw_hpz440_temp, OID_AUTO, cpu1_celsius,
    CTLTYPE_INT | CTLFLAG_RD | CTLFLAG_MPSAFE,
    0, 14, hpz440_sysctl_sensor, "I", "CPU1 Temperature Celsius");

SYSCTL_PROC(_hw_hpz440_temp, OID_AUTO, ambient_celsius,
    CTLTYPE_INT | CTLFLAG_RD | CTLFLAG_MPSAFE,
    0, 15, hpz440_sysctl_sensor, "I", "System Ambient Temperature Celsius");

static int
hpz440_modevent(module_t mod, int type, void *data)
{
    switch (type) {
    case MOD_LOAD:
        printf("hpz440sensors: loaded\n");
        return (0);

    case MOD_UNLOAD:
        printf("hpz440sensors: unloaded\n");
        return (0);

    default:
        return (EOPNOTSUPP);
    }
}

static moduledata_t hpz440_mod = {
    "hpz440sensors",
    hpz440_modevent,
    NULL
};

DECLARE_MODULE(hpz440sensors, hpz440_mod, SI_SUB_DRIVERS, SI_ORDER_MIDDLE);
MODULE_DEPEND(hpz440sensors, acpi, 1, 1, 1);
