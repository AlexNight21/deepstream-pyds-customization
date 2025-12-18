namespace CustomObjectDoc
{
    constexpr const char* descr = R"pyds(

        :ivar var1: *str*, var1.
        :ivar var2: *str*, var2.")pyds";

    constexpr const char* cast=R"pyds(casts to :class:`NvDsCustomObject` object, call pyds.NvDsCustomObject(data))pyds";
}