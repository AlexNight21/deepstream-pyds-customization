'''
This is a minimal illustrative example showing how a custom 
NvDsCustomObject can be attached to NvDsEventMsgMeta.

This is NOT a full DeepStream pipeline implementation.

------------------------------------------------------
nvmsgconv component configuration

nvmsgconv_config_file: path to the nvmsgconv config file
nvmsgconv_lib: path to the libnvds_msgconv.so file 
    (usually /opt/nvidia/deepstream/deepstream-7.1/sources/libs/nvmsgconv/libnvds_msgconv.so)

nvmsgconv.set_property("config", nvmsgconv_config_file)
nvmsgconv.set_property("payload-type", 0)
nvmsgconv.set_property("msg2p-lib", nvmsgconv_lib)
'''


import pyds
import sys
from gi.repository import Gst


def broker_send_info_probe(pad, info, u_data):
    frame_number = 0
    
    gst_buffer = info.get_buffer()
    if not gst_buffer:
        return

    batch_meta = pyds.gst_buffer_get_nvds_batch_meta(hash(gst_buffer))
    if not batch_meta:
        return Gst.PadProbeReturn.OK

    l_frame = batch_meta.frame_meta_list

    while l_frame is not None:
        try:
            frame_meta = pyds.NvDsFrameMeta.cast(l_frame.data)
        except StopIteration:
            continue

        # get frame meta data
        frame_number = frame_meta.frame_num

        try:
            l_frame = l_frame.next
        except StopIteration:
            break

    if frame_number % 30 == 0:
        user_event_meta = pyds.nvds_acquire_user_meta_from_pool(batch_meta)
        if user_event_meta:
            msg_meta = pyds.alloc_nvds_event_msg_meta(user_event_meta)
            msg_meta = pyds.NvDsEventMsgMeta.cast(msg_meta)

            msg_meta.type = pyds.NvDsEventType.NVDS_EVENT_ENTRY
            msg_meta.objType = pyds.NvDsObjectType.NVDS_OBJECT_TYPE_CUSTOM

            obj = pyds.alloc_nvds_custom_object()
            obj = pyds.NvDsCustomObject.cast(obj)

            obj.var1 = "custom_data_1"
            obj.var2 = "custom_data_2"

            msg_meta.extMsg = obj
            msg_meta.extMsgSize = sys.getsizeof(pyds.NvDsCustomObject)

            user_event_meta.user_meta_data = msg_meta
            user_event_meta.base_meta.meta_type = pyds.NvDsMetaType.NVDS_EVENT_MSG_META
            pyds.nvds_add_user_meta_to_frame(frame_meta, user_event_meta)
        else:
            Gst.error("Error in attaching event meta to buffer\n")

    # release lock after updating metadata
    pyds.nvds_release_meta_lock(batch_meta)

    return Gst.PadProbeReturn.OK
