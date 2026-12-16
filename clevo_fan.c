#include <linux/module.h>
#include <linux/acpi.h>
#include <linux/err.h>
#include <linux/hwmon.h>
#include <linux/hwmon-sysfs.h>

static struct device *hwdev;

static ssize_t fan_show(struct device *dev, struct device_attribute *da, char *buf)
{
    u8 reg = to_sensor_dev_attr(da)->index, hi, lo;
    int raw;

    if (ec_read(reg, &hi) || ec_read(reg + 1, &lo))
        return -EIO;
    raw = (hi << 8) | lo;
    return sysfs_emit(buf, "%d\n", raw ? 2156220 / raw : 0);
}

static SENSOR_DEVICE_ATTR_RO(fan1_input, fan, 0xD0);
static SENSOR_DEVICE_ATTR_RO(fan2_input, fan, 0xD2);
static SENSOR_DEVICE_ATTR_RO(fan3_input, fan, 0xD4);

static struct attribute *clevo_attrs[] = {
    &sensor_dev_attr_fan1_input.dev_attr.attr,
    &sensor_dev_attr_fan2_input.dev_attr.attr,
    &sensor_dev_attr_fan3_input.dev_attr.attr,
    NULL
};
ATTRIBUTE_GROUPS(clevo);

static int __init clevo_init(void)
{
    hwdev = hwmon_device_register_with_groups(NULL, "clevo_ec", NULL, clevo_groups);
    return PTR_ERR_OR_ZERO(hwdev);
}

static void __exit clevo_exit(void)
{
    hwmon_device_unregister(hwdev);
}

module_init(clevo_init);
module_exit(clevo_exit);
MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("Clevo EC fan tachometers");
