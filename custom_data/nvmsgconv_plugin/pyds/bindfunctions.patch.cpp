m.def("glist_get_nvds_custom_object",
        [](void *data) {
            return (NvDsCustomObject *) data;
        },
        py::return_value_policy::reference);