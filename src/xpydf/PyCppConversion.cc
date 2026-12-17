#include <stdio.h>
#include <iostream>
#include <map>

#include "Python.h"

#include "PdfLoader.h"
#include "PyCppConversion.h"

using namespace std;

// ------------------- Memory helper -------------------

static int setItem(PyObject *dict, const char *key, PyObject *val) {
    if (!val) return -1;
    int rc = PyDict_SetItemString(dict, key, val);
    Py_DECREF(val);
    return rc;
}
// ------------------- Helpers for converting between Python and C++ -------------------

PyObject *vectorStringToList(const vector<string	> &data) {
    PyObject *listObj = PyList_New(data.size());
    if (!listObj) throw logic_error("Unable to allocate memory for Python list");

    for (size_t i = 0; i < data.size(); i++) {
        PyObject *num = PyBytes_FromStringAndSize(data[i].c_str(), data[i].size());

        if (!num) {
            Py_DECREF(listObj);
            throw logic_error("Unable to allocate memory for Python string");
        }

        PyList_SET_ITEM(listObj, i, num);
    }

    return listObj;
}

PyObject *vectorPagesToList(const std::vector<PageImageInfo> &data) {
    PyObject *listObj = PyList_New(data.size());
    if (!listObj) throw logic_error("Unable to allocate memory for Python list");

    for (size_t i = 0; i < data.size(); i++) {
        PyObject *dictObj = PyDict_New();
        if (!dictObj) throw logic_error("Unable to allocate memory for Python dict");

        setItem(dictObj, "page_number", PyLong_FromLong((long)data[i].pageNum));
        setItem(dictObj, "width", PyFloat_FromDouble(data[i].width));
        setItem(dictObj, "height", PyFloat_FromDouble(data[i].height));
        setItem(dictObj, "images", vectorImagesToList(data[i].images));

        PyList_SET_ITEM(listObj, i, dictObj);
    }

    return listObj;
}

PyObject *vectorImagesToList(const std::vector<ImageInfo> &data) {
    PyObject *listObj = PyList_New(data.size());
    if (!listObj) throw logic_error("Unable to allocate memory for Python list");

    for (size_t i = 0; i < data.size(); i++) {
        PyObject *dictObj = PyDict_New();
        if (!dictObj) throw logic_error("Unable to allocate memory for Python dict");

        setItem(dictObj, "width", PyFloat_FromDouble(data[i].width));
        setItem(dictObj, "height", PyFloat_FromDouble(data[i].height));

        PyList_SET_ITEM(listObj, i, dictObj);
    }

    return listObj;
}
