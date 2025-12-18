# nvmsgconv plugin and pyds customization guide

## Description
This guide demonstrates how to create a custom structure **NvDsCustomObject** with **var1** and **var2** attributes and attach it to the **extMsg** attribute of the **NvDsEventMsgMeta** structure for sending it to a message broker.

The guide shows only the **required code changes**, not full source files.
You are expected to adapt these snippets to your own data model and
DeepStream version.

The changes affect multiple DeepStream components:
- metadata structures (nvdsmeta)
- nvmsgconv plugin
- Python bindings (pyds)

The required file paths are shown in the [file paths](#file-paths) section.
After applying the changes you need to rebuild components (see [rebuild and install](#rebuild-and-install)).

Disclaimer:
- This guide does not provide complete source files.
- Only the relevant code fragments are shown.
- You must integrate them manually into your DeepStream installation.

## File paths
All paths below are relative to the following working directory:
*/opt/nvidia/deepstream/deepstream-7.1/sources*

Paths to main Deepstream files:  
1. nvdsmeta files:
    - nvdsmeta_schema.patch.h: *./includes/nvdsmeta_schema.h*

2. pyds files:
    - functionsdoc.patch.h: *./deepstream_python_apps/bindings/docstrings/functionsdoc.h*
    - schemadoc.patch.h: *./deepstream_python_apps/bindings/docstrings/schemadoc.h*
    - bindfunctions.patch.cpp: *./deepstream_python_apps/bindings/src/bindfunctions.cpp*
    - bindschema.patch.cpp: *./deepstream_python_apps/bindings/src/bindschema.cpp*

3. nvmsgconv lib files:
    - deepstream_schema.patch.h: *./libs/nvmsgconv/deepstream_schema/deepstream_schema.h*
    - eventmsg_payload.patch.cpp: *./libs/nvmsgconv/deepstream_schema/eventmsg_payload.cpp*
    - nvmsgconv.patch.cpp: *./libs/nvmsgconv/nvmsgconv.cpp*

## Rebuild and install
All commands below are executed from:
*/opt/nvidia/deepstream/deepstream-7.1/sources*

Rebuild and install pyds:
<pre>
cd deepstream_python_apps/bindings
python3 -m build
cd dist
pip3 install ./pyds-*.whl
</pre>

Build and install nvmsgconv lib:
<pre>
cd libs/nvmsgconv
make install
</pre>