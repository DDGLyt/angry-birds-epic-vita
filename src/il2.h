#pragma once
#include "so.h"
#define IL2API(X) \
X(int, init, const char *) X(void, set_data_dir, const char *) X(void, set_config_dir, const char *) X(void, add_internal_call, const char *, void *) \
X(void *, domain_get, void) X(void **, domain_get_assemblies, void *, size_t *) X(void *, assembly_get_image, void *) X(const char *, image_get_name, void *) X(size_t, image_get_class_count, void *) X(void *, image_get_class, void *, size_t) X(void *, method_get_declaring_type, void *) \
X(void *, class_from_name, void *, const char *, const char *) X(void *, class_get_method_from_name, void *, const char *, int) X(void *, runtime_invoke, void *, void *, void **, void **) \
X(void, native_stack_trace, void *, u32 **, int *, char **, char **) X(void, format_exception, void *, char *, int) X(void, format_stack_trace, void *, char *, int) X(void *, string_new_utf16, const u16 *, int) X(void *, string_new_len, const char *, u32) X(u16 *, string_chars, void *) X(int, string_length, void *) \
X(void, gc_collect, int) X(i64, gc_get_used_size, void) X(i64, gc_get_heap_size, void) X(int, gc_collect_a_little, void) X(int, gc_is_incremental, void) X(i64, gc_get_max_time_slice_ns, void) X(void, gc_set_max_time_slice_ns, i64) X(void, gc_set_mode, int) X(void, gc_wbarrier_set_field, void *, void **, void *) \
X(void *, class_get_methods, void *, void **) X(void *, method_get_param, void *, u32) X(u32, method_get_param_count, void *) X(const char *, method_get_name, void *) X(u32, method_get_flags, void *, u32 *) \
X(char *, type_get_name, void *) X(int, type_get_type, void *) X(void *, type_get_object, void *) X(void, free, void *) X(void *, array_new, void *, uintptr_t) X(void *, array_class_get, void *, u32) \
X(void *, object_new, void *) X(void, runtime_object_init, void *) X(void, runtime_class_init, void *) X(void *, object_get_class, void *) X(void *, object_unbox, void *) X(void *, object_get_virtual_method, void *, void *) X(void *, value_box, void *, void *) \
X(void *, gchandle_new, void *, int) X(void *, gchandle_get_target, void *) X(void, gchandle_free, void *) \
X(void *, class_get_fields, void *, void **) X(const char *, field_get_name, void *) X(void *, field_get_type, void *) X(size_t, field_get_offset, void *) X(int, field_get_flags, void *) X(bool, field_has_attribute, void *, void *) \
X(void *, class_get_field_from_name, void *, const char *) X(void, field_static_get_value, void *, void *) X(void *, class_get_parent, void *) X(const char *, class_get_namespace, void *) X(const char *, class_get_name, void *) X(void *, class_get_declaring_type, void *) \
X(void *, class_from_type, void *) X(void *, class_from_system_type, void *) X(void *, class_get_type, void *) X(int, class_get_flags, void *) X(void *, class_get_element_class, void *) X(bool, class_is_valuetype, void *) X(bool, class_is_enum, void *) \
X(int, class_array_element_size, void *) X(int, class_value_size, void *, u32 *) X(bool, class_is_abstract, void *) X(bool, class_is_generic, void *) X(bool, class_is_inflated, void *) X(void *, class_enum_basetype, void *) X(void *, class_get_image, void *) X(int, class_get_rank, void *) \
X(bool, class_is_subclass_of, void *, void *, bool) X(bool, class_is_assignable_from, void *, void *) X(bool, class_is_interface, void *) X(void *, class_get_interfaces, void *, void **) \
X(void *, custom_attrs_from_class, void *) X(void *, custom_attrs_get_attr, void *, void *) X(void, custom_attrs_free, void *) X(void *, thread_attach, void *) X(void, raise_exception, void *) X(void *, exception_from_name_msg, void *, const char *, const char *, const char *)
#define X(r, n, ...) extern "C" r (*i2_##n)(__VA_ARGS__);
IL2API(X)
#undef X
void il2_link();
