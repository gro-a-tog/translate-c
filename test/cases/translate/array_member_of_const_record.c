struct info {
    unsigned channels;
    unsigned position[4];
};
int add(int count, ...);
int through_pointer(const struct info *info) {
    return add(1, info->position);
}
int of_const_record(void) {
    const struct info info = {0};
    return add(1, info.position);
}
int of_plain_record(struct info *info) {
    return add(1, info->position);
}

// translate
//
// pub export fn through_pointer(arg_info_1: [*c]const struct_info) c_int {
//     var info_1 = arg_info_1;
//     _ = &info_1;
//     return add(1, @as([*c]c_uint, @ptrCast(@alignCast(@constCast(&info_1.*.position)))));
// }
// pub export fn of_const_record() c_int {
//     const info_1: struct_info = struct_info{
//         .channels = 0,
//         .position = __helpers.zeroes([4]c_uint),
//     };
//     _ = &info_1;
//     return add(1, @as([*c]c_uint, @ptrCast(@alignCast(@constCast(&info_1.position)))));
// }
// pub export fn of_plain_record(arg_info_1: [*c]struct_info) c_int {
//     var info_1 = arg_info_1;
//     _ = &info_1;
//     return add(1, @as([*c]c_uint, @ptrCast(@alignCast(&info_1.*.position))));
// }
